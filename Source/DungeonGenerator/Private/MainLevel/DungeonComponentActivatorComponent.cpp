/**
 * @author      Shun Moriya
 * @copyright   2023- Shun Moriya
 * All Rights Reserved.
 */

#include "MainLevel/DungeonComponentActivatorComponent.h"
#include "MainLevel/DungeonMainLevelScriptActor.h"
#include "Core/Debug/BuildInformation.h"
#include "Core/Debug/Debug.h"
#include "SubActor/DungeonPointLightComponent.h"
#include "SubActor/DungeonSpotLightComponent.h"
#include <AIController.h>
#include <BrainComponent.h>
#include <Components/PrimitiveComponent.h>
#include <Engine/Level.h>
#include <Engine/World.h>

static constexpr double DisplacementOfInitialLocation = 100;
static constexpr double MovementDetectionDistance = 1;
static constexpr float DungeonLightVisibilityFadeInTime = 1.0f;
static constexpr float DungeonLightVisibilityFadeOutTime = 0.5f;

namespace
{
	void SetDungeonLightAwareVisibility(USceneComponent* sceneComponent, const bool visible, const float fadeInTime, const float fadeOutTime)
	{
		if (UDungeonSpotLightComponent* dungeonSpotLightComponent = Cast<UDungeonSpotLightComponent>(sceneComponent))
		{
			visible ? dungeonSpotLightComponent->TurnOn(fadeInTime) : dungeonSpotLightComponent->TurnOff(fadeOutTime);
			return;
		}

		if (UDungeonPointLightComponent* dungeonPointLightComponent = Cast<UDungeonPointLightComponent>(sceneComponent))
		{
			visible ? dungeonPointLightComponent->TurnOn(fadeInTime) : dungeonPointLightComponent->TurnOff(fadeOutTime);
			return;
		}

		if (IsValid(sceneComponent))
			sceneComponent->SetVisibility(visible);
	}
}

UDungeonComponentActivatorComponent::UDungeonComponentActivatorComponent(const FObjectInitializer& objectInitializer)
	: Super(objectInitializer)
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;

	// GameThread以外からの呼び出しを許可
	PrimaryComponentTick.bRunOnAnyThread = true;
}

FVector UDungeonComponentActivatorComponent::GetPartitionRegistrationWorldLocation(const AActor* ownerActor) const noexcept
{
	if (bHasFixedPartitionRegistrationWorldLocation)
		return mFixedPartitionRegistrationWorldLocation;
	if (IsValid(ownerActor))
		return ownerActor->GetActorLocation();
	return FVector::ZeroVector;
}

bool UDungeonComponentActivatorComponent::HasFixedPartitionRegistrationWorldLocation() const noexcept
{
	return bHasFixedPartitionRegistrationWorldLocation;
}

void UDungeonComponentActivatorComponent::BeginPlay()
{
	Super::BeginPlay();

	if (const auto* ownerActor = GetOwner())
	{
		const FVector registrationLocation = GetPartitionRegistrationWorldLocation(ownerActor);

		/*
		 * サブレベル上のアクターがUDungeonComponentActivatorComponentを所有している事があるので
		 * パーシスタントレベルから直接ADungeonMainLevelScriptActorを取得するようにしている
		 */
		if (const auto* world = GetWorld())
		{
			if (IsValid(world->PersistentLevel))
			{
				if (auto* levelScript = Cast<ADungeonMainLevelScriptActor>(world->PersistentLevel->GetLevelScriptActor()))
				{
					mDungeonLevelScriptActor = levelScript;

					// 動かないならTick不要
					const auto* rootSceneComponent = ownerActor->GetRootComponent();
					const bool bHasFixedRegistrationLocation = HasFixedPartitionRegistrationWorldLocation();
					if (bHasFixedRegistrationLocation || (rootSceneComponent && rootSceneComponent->Mobility != EComponentMobility::Movable))
					{
						if (!bHasFixedRegistrationLocation)
						{
							DUNGEON_GENERATOR_VERBOSE(TEXT("The tick is stopped because the Mobility of actor ‘%s’ is Static."), *ownerActor->GetName());
						}
						if (bHasFixedRegistrationLocation)
						{
							DUNGEON_GENERATOR_VERBOSE(TEXT("The tick is stopped because actor '%s' uses a fixed partition registration location."), *ownerActor->GetName());
						}
						SetComponentTickEnabled(false);
					}

					// 初回起動のため少しずらした座標を記録
					mLastLocation = registrationLocation + FVector(0, DisplacementOfInitialLocation, 0);

					// 制御対象のポイントライト派生クラスを回収
					for (auto* component : ownerActor->GetComponents())
					{
						// ポイントライト派生クラスか？
						auto* pointLightComponent = Cast<UPointLightComponent>(component);
						if (IsValid(pointLightComponent))
						{
							// 影を落とすライトのみ対象、BeginPlay以降にCastShadowsを変更しても制御対象には含まれない
							if (pointLightComponent->CastShadows)
							{
								// 静的ライト以外なら制御対象として登録
								if (pointLightComponent->Mobility != EComponentMobility::Type::Static)
								{
									FDungeonControlledPointAndSpotLight controlledLight;
									controlledLight.Component = pointLightComponent;
									controlledLight.InitialVisibility = pointLightComponent->IsVisible();
									controlledLight.InitialCastShadows = pointLightComponent->CastShadows;
									controlledLight.EnabledByManager = controlledLight.InitialVisibility;
									mControlledPointAndSpotLights.emplace_back(std::move(controlledLight));
								}
							}
						}
					}
					mControlledPointAndSpotLights.shrink_to_fit();
				}
			}
		}

		// ADungeonMainLevelScriptActorではないならTick不要
		if (mDungeonLevelScriptActor.Get() == nullptr)
		{
			DUNGEON_GENERATOR_VERBOSE(TEXT("Stopping tick because persistent script for actor ‘%s’ not found."), *ownerActor->GetName());
			SetComponentTickEnabled(false);
		}

		TickImplement(registrationLocation);
	}
}

void UDungeonComponentActivatorComponent::EndPlay(const EEndPlayReason::Type endPlayReason)
{
	Super::EndPlay(endPlayReason);

	mDungeonLevelScriptActor.Reset();

#if WITH_EDITOR
	if (const auto* ownerActor = GetOwner())
	{
		DUNGEON_GENERATOR_VERBOSE(TEXT("Component control finished for actor '%s'"), *ownerActor->GetName());
	}
#endif
}

void UDungeonComponentActivatorComponent::TickComponent(float deltaTime, enum ELevelTick tickType, FActorComponentTickFunction* thisTickFunction)
{
	Super::TickComponent(deltaTime, tickType, thisTickFunction);

	if (const auto* ownerActor = GetValid(GetOwner()))
	{
		// 移動した？
		const FVector currentLocation = GetPartitionRegistrationWorldLocation(ownerActor);
		if (FVector::DistSquared(mLastLocation, currentLocation) >= MovementDetectionDistance * MovementDetectionDistance)
		{
			TickImplement(currentLocation);
			mLastLocation = currentLocation;
		}
	}
}

void UDungeonComponentActivatorComponent::RefreshPartitionRegistration(ADungeonMainLevelScriptActor* dungeonMainLevelScriptActor)
{
	if (UDungeonPartition* lastDungeonPartition = mLastDungeonPartition.Get())
	{
		lastDungeonPartition->UnregisterActivatorComponent(this);
	}
	mLastDungeonPartition.Reset();

	mDungeonLevelScriptActor = dungeonMainLevelScriptActor;

	if (const auto* ownerActor = GetOwner())
	{
		const FVector currentLocation = GetPartitionRegistrationWorldLocation(ownerActor);
		TickImplement(currentLocation);
		mLastLocation = currentLocation;
	}
}

void UDungeonComponentActivatorComponent::TickImplement(const FVector& location)
{
	// ADungeonMainLevelScriptActorではないならTick不要
	if (const auto* levelScript = mDungeonLevelScriptActor.Get())
	{
		uint16 gridIdentifier;
		if (levelScript->FindGridIdentifier(location, gridIdentifier))
			SetGridIdentifier(gridIdentifier);
		else
			ResetGridIdentifier();

#if WITH_EDITOR && (UE_BUILD_SHIPPING == 0)
		if (levelScript->IsEnableLoadControl())
		{
#endif
			// 新しい座標のUDungeonPartitionを検索
			auto* currentDungeonPartition = levelScript->Find(location);

			// 古い座標のUDungeonPartitionを検索
			auto* lastDungeonPartition = mLastDungeonPartition.Get();

			// UDungeonPartitionを移動した？
			if (lastDungeonPartition != currentDungeonPartition)
			{
#if WITH_EDITOR
				if (const auto* ownerActor = GetOwner())
				{
					DUNGEON_GENERATOR_VERBOSE(TEXT("Actor '%s' has been registered for partitioning"), *ownerActor->GetName());
				}
#endif

				// 古いUDungeonPartitionから退出
				if (IsValid(lastDungeonPartition))
				{
					lastDungeonPartition->UnregisterActivatorComponent(this);
				}

				// 新しいUDungeonPartitionに登録
				if (IsValid(currentDungeonPartition))
				{
					currentDungeonPartition->RegisterActivatorComponent(this);
				}

				mLastDungeonPartition = currentDungeonPartition;
			}
#if WITH_EDITOR && (UE_BUILD_SHIPPING == 0)
		}
#endif
	}
}

/*
 * Restores every managed light to the visibility and shadow state recorded at BeginPlay.
 * 全ての管理対象ライトをBeginPlay時に記録した表示状態と影生成状態へ復元します。
 */
void UDungeonComponentActivatorComponent::RestoreControlledPointAndSpotLightStates()
{
	EachControlledPointAndSpotLight([](FDungeonControlledPointAndSpotLight& controlledLight)
		{
			if (UPointLightComponent* pointLightComponent = controlledLight.Component.Get())
			{
				controlledLight.EnabledByManager = controlledLight.InitialVisibility;
				SetDungeonLightAwareVisibility(pointLightComponent, controlledLight.InitialVisibility, 0.f, 0.f);
				pointLightComponent->SetCastShadows(controlledLight.InitialCastShadows);
			}
		}
	);
}

void UDungeonComponentActivatorComponent::CallPartitionActivate()
{
#if WITH_EDITOR
	if (const auto* ownerActor = GetOwner())
	{
		DUNGEON_GENERATOR_VERBOSE(TEXT("Activate the near component of Actor '%s'"), *ownerActor->GetName());
	}
#endif

	if (EnableComponentActivationControl)
		LoadComponentActivation(EDungeonComponentActivateReason::Partition);

	if (EnableCollisionEnableControl)
		LoadCollisionEnable(EDungeonComponentActivateReason::Partition);

	if (EnableComponentVisibilityControl)
		LoadVisibility(EDungeonComponentActivateReason::Partition);

	if (EnableOwnerActorTickControl)
		LoadActorTickEnable(EDungeonComponentActivateReason::Partition);

	if (EnableOwnerActorAiControl)
		LoadAiLogic(EDungeonComponentActivateReason::Partition, TEXT("DungeonActivatorComponent"));
}

void UDungeonComponentActivatorComponent::CallPartitionInactivate()
{
	auto* owner = GetOwner();
	if (IsValid(owner))
	{
#if WITH_EDITOR
		DUNGEON_GENERATOR_VERBOSE(TEXT("Deactivate the near component of Actor '%s'"), *owner->GetName());
#endif

		if (EnableComponentActivationControl)
			SaveAndDisableComponentActivation(EDungeonComponentActivateReason::Partition, owner);

		if (EnableCollisionEnableControl)
			SaveAndDisableCollisionEnable(EDungeonComponentActivateReason::Partition, owner);

		if (EnableComponentVisibilityControl)
			SaveAndDisableVisibility(EDungeonComponentActivateReason::Partition, owner);

		if (EnableOwnerActorTickControl)
			SaveAndDisableActorTickEnable(EDungeonComponentActivateReason::Partition, owner);

		if (EnableOwnerActorAiControl)
		{
			if (const auto* ownerPawn = Cast<APawn>(owner))
				SaveAndStopAiLogic(EDungeonComponentActivateReason::Partition, TEXT("DungeonActivatorComponent"), ownerPawn);
		}
	}
}

// Actor
void UDungeonComponentActivatorComponent::SaveAndDisableActorTickEnable(const EDungeonComponentActivateReason activateReason)
{
	if (auto* owner = GetValid(GetOwner()))
		SaveAndDisableActorTickEnable(activateReason, owner);
}

void UDungeonComponentActivatorComponent::SaveAndDisableActorTickEnable(const EDungeonComponentActivateReason activateReason, AActor* owner)
{
	const bool previousEnabled = mIsTickEnabled.all();
	mIsTickEnabled.reset(static_cast<size_t>(activateReason));
	const bool currentEnabled = mIsTickEnabled.all();
	if (previousEnabled != currentEnabled)
	{
		mTickSaver = owner->IsActorTickEnabled();
		owner->SetActorTickEnabled(false);
	}
}

void UDungeonComponentActivatorComponent::LoadActorTickEnable(const EDungeonComponentActivateReason activateReason)
{
	const bool previousEnabled = mIsTickEnabled.all();
	mIsTickEnabled.set(static_cast<size_t>(activateReason));
	const bool currentEnabled = mIsTickEnabled.all();
	if (previousEnabled != currentEnabled)
	{
		if (auto* owner = GetOwner())
		{
			owner->SetActorTickEnabled(mTickSaver);
		}
	}
}

// Component
void UDungeonComponentActivatorComponent::SaveAndDisableComponentActivation(const EDungeonComponentActivateReason activateReason)
{
	const auto* owner = GetOwner();
	if (IsValid(owner))
		SaveAndDisableComponentActivation(activateReason, owner);
}

void UDungeonComponentActivatorComponent::SaveAndDisableComponentActivation(const EDungeonComponentActivateReason activateReason, const AActor* owner)
{
	const bool previousEnabled = mComponentActivation.all();
	mComponentActivation.reset(static_cast<size_t>(activateReason));
	const bool currentEnabled = mComponentActivation.all();
	if (previousEnabled != currentEnabled)
	{
		// Deactivate after preserving component activation
		mComponentActivationSaver.Stash(owner, [](UActorComponent* component)
			{
				std::pair<bool, bool> result;
				result.second = component->IsActive();
				result.first = result.second
					// && Cast<UDungeonComponentActivatorComponent>(component) == nullptr
					// && Cast<UGameplayTasksComponent>(component) == nullptr
					;
				if (result.first)
				{
					component->Deactivate();
				}

				return result;
			}
		);
	}
}

void UDungeonComponentActivatorComponent::LoadComponentActivation(const EDungeonComponentActivateReason activateReason)
{
	const bool previousEnabled = mComponentActivation.all();
	mComponentActivation.set(static_cast<size_t>(activateReason));
	const bool currentEnabled = mComponentActivation.all();
	if (previousEnabled != currentEnabled)
	{
		// Restore component activation
		mComponentActivationSaver.Pop([](UActorComponent* component, const bool activation)
			{
				component->SetActive(activation);
			}
		);
	}
}

// Collision
void UDungeonComponentActivatorComponent::SaveAndDisableCollisionEnable(const EDungeonComponentActivateReason activateReason)
{
	const auto* owner = GetOwner();
	if (IsValid(owner))
		SaveAndDisableCollisionEnable(activateReason, owner);
}

void UDungeonComponentActivatorComponent::SaveAndDisableCollisionEnable(const EDungeonComponentActivateReason activateReason, const AActor* owner)
{
	const bool previousEnabled = mComponentCollisionEnabled.all();
	mComponentCollisionEnabled.reset(static_cast<size_t>(activateReason));
	const bool currentEnabled = mComponentCollisionEnabled.all();
	if (previousEnabled != currentEnabled)
	{
		mComponentCollisionEnabledSaver.Stash(owner, [](UActorComponent* component)
			{
				constexpr std::pair<bool, ECollisionEnabled::Type> NotControlled{ false, ECollisionEnabled::NoCollision };

				auto* primitiveComponent = Cast<UPrimitiveComponent>(component);
				if (primitiveComponent == nullptr)
					return NotControlled;

				/*
				 * ナビゲーションに影響しているコンポーネントのコリジョンを切り替えると、
				 * IsNavigationRelevantが変化してNavOctreeの登録解除と再登録が発生し、
				 * Dynamic設定のNavMeshではその範囲のタイルが再生成されます。
				 * 静止したコリジョンは誰もクエリしなければ負荷がほとんどないため、制御対象から除外します。
				 */
				if (primitiveComponent->IsNavigationRelevant())
					return NotControlled;

				const std::pair<bool, ECollisionEnabled::Type> result{ true, primitiveComponent->GetCollisionEnabled() };
				primitiveComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
				return result;
			}
		);
	}
}

void UDungeonComponentActivatorComponent::LoadCollisionEnable(const EDungeonComponentActivateReason activateReason)
{
	const bool previousEnabled = mComponentCollisionEnabled.all();
	mComponentCollisionEnabled.set(static_cast<size_t>(activateReason));
	const bool currentEnabled = mComponentCollisionEnabled.all();
	if (previousEnabled != currentEnabled)
	{
		mComponentCollisionEnabledSaver.Pop([](UActorComponent* component, const ECollisionEnabled::Type activation)
			{
				if (auto* primitiveComponent = Cast<UPrimitiveComponent>(component))
				{
					primitiveComponent->SetCollisionEnabled(activation);
				}
			}
		);
	}
}

// Visibility
void UDungeonComponentActivatorComponent::SaveAndDisableVisibility(const EDungeonComponentActivateReason activateReason)
{
	const auto* owner = GetOwner();
	if (IsValid(owner))
		SaveAndDisableVisibility(activateReason, owner);
}

void UDungeonComponentActivatorComponent::SaveAndDisableVisibility(const EDungeonComponentActivateReason activateReason, const AActor* owner)
{
	const bool previousEnabled = mComponentVisibility.all();
	mComponentVisibility.reset(static_cast<size_t>(activateReason));
	const bool currentEnabled = mComponentVisibility.all();
	if (previousEnabled != currentEnabled)
	{
		mComponentVisibilitySaver.Stash(owner, [](UActorComponent* component)
			{
				std::pair<bool, bool> result;

				auto* sceneComponent = Cast<USceneComponent>(component);
				result.first = result.second = IsValid(sceneComponent) && sceneComponent->IsVisible();
				if (result.first)
				{
					SetDungeonLightAwareVisibility(sceneComponent, false, DungeonLightVisibilityFadeInTime, DungeonLightVisibilityFadeOutTime);
				}
				else
				{
					result.first = false;
				}

				return result;
			}
		);
	}
}

void UDungeonComponentActivatorComponent::LoadVisibility(const EDungeonComponentActivateReason activateReason)
{
	const bool previousEnabled = mComponentVisibility.all();
	mComponentVisibility.set(static_cast<size_t>(activateReason));
	const bool currentEnabled = mComponentVisibility.all();
	if (previousEnabled != currentEnabled)
	{
		mComponentVisibilitySaver.Pop([](UActorComponent* component, const bool activation)
			{
				if (auto* sceneComponent = Cast<USceneComponent>(component))
				{
					SetDungeonLightAwareVisibility(sceneComponent, activation, DungeonLightVisibilityFadeInTime, DungeonLightVisibilityFadeOutTime);
				}
			}
		);
	}
}

// AI
void UDungeonComponentActivatorComponent::SaveAndStopAiLogic(const EDungeonComponentActivateReason activateReason, const FString& reason)
{
	if (const auto* owner = Cast<APawn>(GetOwner()))
	{
		if (IsValid(owner))
			SaveAndStopAiLogic(activateReason, reason, owner);
	}
}

void UDungeonComponentActivatorComponent::SaveAndStopAiLogic(const EDungeonComponentActivateReason activateReason, const FString& reason, const APawn* owner)
{
	if (mLogicEnabled.all())
	{
		if (auto* controller = owner->GetController<AAIController>())
		{
			UBrainComponent* brain = controller->BrainComponent;
			if (IsValid(brain) == true && brain->IsPaused() == false)
			{
				brain->PauseLogic(reason);

				controller->StopMovement();
				controller->ClearFocus(EAIFocusPriority::Move);
			}
		}
	}

	mLogicEnabled.reset(static_cast<size_t>(activateReason));
}

void UDungeonComponentActivatorComponent::LoadAiLogic(const EDungeonComponentActivateReason activateReason, const FString& reason)
{
	if (mLogicEnabled.set(static_cast<size_t>(activateReason)).all())
	{
		if (const auto* owner = Cast<APawn>(GetOwner()))
		{
			if (auto* controller = owner->GetController<AAIController>())
			{
				UBrainComponent* brain = controller->BrainComponent;
				if (IsValid(brain) && brain->IsPaused())
				{
					brain->ResumeLogic(reason);
				}
			}
		}
	}
}
