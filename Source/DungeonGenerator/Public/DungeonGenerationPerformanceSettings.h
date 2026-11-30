/**
 * @author      Shun Moriya
 * @copyright   2026- Shun Moriya
 * All Rights Reserved.
 */

#pragma once
#include <CoreMinimal.h>
#include "DungeonGenerationPerformanceSettings.generated.h"

/**
 * Per-frame limits for deferred Actor spawning.
 * 遅延Actor生成に使用するフレーム単位の上限設定です。
 */
USTRUCT(BlueprintType)
struct DUNGEONGENERATOR_API FDungeonActorSpawnPerformanceSettings
{
	GENERATED_BODY()

	/**
	 * Whether queued Actor spawn requests are distributed across game frames.
	 * キューに登録されたActor生成要求を複数のゲームフレームへ分散するかを指定します。
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DungeonGenerator|Generation Performance|Actor Spawn", meta = (ToolTip = "Distributes queued Actor spawn requests across game frames. Disable this to process every request synchronously after core dungeon generation."))
	bool bUseDeferredSpawn = false;

	/**
	 * Maximum Actor spawn requests processed per frame. Zero means unlimited.
	 * 1フレームで処理するActor生成要求数の上限です。0は無制限です。
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DungeonGenerator|Generation Performance|Actor Spawn", meta = (ClampMin = "0", ToolTip = "Maximum Actor spawn requests processed per frame, including failed and cancelled requests. Use 0 for unlimited."))
	int32 MaxSpawnRequestsPerFrame = 0;

	/**
	 * Maximum milliseconds spent processing Actor spawn requests per frame. Zero means unlimited.
	 * 1フレームでActor生成要求の処理に使用する最大ミリ秒です。0は無制限です。
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DungeonGenerator|Generation Performance|Actor Spawn", meta = (ClampMin = "0.0", ToolTip = "Maximum milliseconds spent processing Actor spawn requests per frame. Use 0 for unlimited. When both limits are set, processing stops at the first limit reached."))
	float MaxSpawnTimeMs = 16.0f;
};


/**
 * Runtime scheduling settings for work distributed after core dungeon generation.
 * ダンジョンのコア生成後に分散処理する作業の実行設定です。
 */
USTRUCT(BlueprintType)
struct DUNGEONGENERATOR_API FDungeonGenerationPerformanceSettings
{
	GENERATED_BODY()

	/**
	 * Deferred Actor spawn settings required before gameplay can begin.
	 * ゲームプレイ開始前に必要な遅延Actor生成設定です。
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DungeonGenerator|Generation Performance", meta = (ToolTip = "Controls queued Actor spawning that must finish before OnGenerationSuccess."))
	FDungeonActorSpawnPerformanceSettings ActorSpawn;

};
