/**
 * @author      Shun Moriya
 * @copyright   2026- Shun Moriya
 * All Rights Reserved.
 */

#pragma once
#include "Environment/DungeonEnvironmentListener.h"
#include "Environment/DungeonEnvironmentSettings.h"
#include <CoreMinimal.h>
#include <Camera/CameraModifier.h>
#include <Subsystems/WorldSubsystem.h>
#include "DungeonEnvironmentSubsystem.generated.h"

class ADungeonGenerateBase;
class APlayerController;
class UDungeonEnvironmentData;
class UExponentialHeightFogComponent;
class UReverbEffect;
class USoundBase;


/**
 * Camera modifier that applies the post process of the environments around one local player.
 * Added to each local player's camera by UDungeonEnvironmentSubsystem; it does nothing on its own.
 * 1人のローカルプレイヤーの周りの環境のポストプロセスを適用するカメラモディファイアです。
 * UDungeonEnvironmentSubsystemが各ローカルプレイヤーのカメラに追加し、単独では何もしません。
 */
UCLASS(ClassGroup = "DungeonGenerator")
class DUNGEONGENERATOR_API UDungeonEnvironmentCameraModifier final : public UCameraModifier
{
	GENERATED_BODY()

};

/**
 * Applies the environments of the generated dungeons to the local players of a game world:
 * post process per local player, and height fog and reverb shared on the machine, following the first local player.
 * It also reports, per local player, the room the player is in and the sound each Separate channel should play.
 * Every local player is evaluated at its camera location, which is also where the engine places the listener.
 * Generated dungeons register themselves when their layout snapshot is built and unregister when it is invalidated.
 * Nothing is replicated; every peer evaluates its own local players.
 * 生成したダンジョンの環境を、ゲームのワールドのローカルプレイヤーに適用します。
 * ポストプロセスはローカルプレイヤーごとに、ハイトフォグと残響は最初のローカルプレイヤーに合わせてマシン全体で共通に適用します。
 * また、ローカルプレイヤーごとに、プレイヤーがいる部屋と、各「分ける」チャンネルが鳴らすべき音を通知します。
 * ローカルプレイヤーはカメラの位置で評価します。エンジンがリスナーを置く位置も同じです。
 * 生成したダンジョンは、レイアウトのスナップショットを作った時に自分を登録し、無効にした時に登録を外します。
 * 何も複製せず、各ピアが自分のローカルプレイヤーを評価します。
 */
UCLASS(ClassGroup = "DungeonGenerator")
class DUNGEONGENERATOR_API UDungeonEnvironmentSubsystem final : public UTickableWorldSubsystem
{
	GENERATED_BODY()

};
