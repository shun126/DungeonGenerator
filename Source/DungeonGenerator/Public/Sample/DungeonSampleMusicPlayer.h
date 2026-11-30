/**
 * @author      Shun Moriya
 * @copyright   2026- Shun Moriya
 * All Rights Reserved.
 */

#pragma once
#include <GameFramework/Actor.h>
#include "DungeonSampleMusicPlayer.generated.h"

class APlayerController;
class UAudioComponent;
class USoundBase;

/**
 * Sample actor that plays the Separate sound of one environment channel as music and crossfades it when it changes.
 * Place it in the level; it follows the first local player. Nothing is replicated, and it does nothing on a dedicated server.
 * Override Change Music in a Blueprint subclass to play the music another way, such as with stingers or Quartz.
 * 環境の1つの「分ける」チャンネルの音を音楽として鳴らし、変わった時にクロスフェードするサンプルActorです。
 * レベルに置くと、最初のローカルプレイヤーに合わせて鳴ります。何も複製せず、専用サーバーでは何もしません。
 * スティンガーやQuartzなど別の方法で鳴らしたい場合は、Blueprintの派生クラスでChange Musicをオーバーライドしてください。
 */
UCLASS(Blueprintable, meta = (ToolTip = "Sample actor that plays the Separate sound of one environment channel as music and crossfades it when it changes. Place it in the level; it follows the first local player. Override Change Music in a Blueprint subclass to play the music another way."))
class DUNGEONGENERATOR_API ADungeonSampleMusicPlayer : public AActor
{
	GENERATED_BODY()

};
