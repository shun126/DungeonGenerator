/**
 * @author      Shun Moriya
 * @copyright   2026- Shun Moriya
 * All Rights Reserved.
 */

#pragma once
#include <CoreMinimal.h>
#include <UObject/Object.h>
#include "DungeonEnvironmentData.generated.h"

class APlayerController;


/**
 * Base class for your own data in an environment. Create a subclass in C++ or Blueprint, add properties,
 * and add it to the Custom Data of the theme, a zone or a room role. The plugin blends the data of the
 * environments around each local player and calls OnEnvironmentDataChanged when the blended values change.
 * Only the properties you can edit on an instance are blended; other variables keep their values, so they can
 * hold runtime state. Nothing is replicated; every machine blends the data for its own local players.
 * 環境に持たせる独自データの基底クラスです。C++かBlueprintで派生クラスを作ってプロパティを足し、
 * テーマ、Zone、Roomの役割のCustom Dataに追加します。プラグインは各ローカルプレイヤーの周りの環境のデータを
 * ブレンドし、ブレンドした値が変わるとOnEnvironmentDataChangedを呼び出します。
 * ブレンドするのはインスタンスで編集できるプロパティだけです。それ以外の変数は値を保つため、実行中の状態を持たせられます。
 * 何も複製せず、各マシンが自分のローカルプレイヤーのためにデータをブレンドします。
 */
UCLASS(Abstract, Blueprintable, BlueprintType, EditInlineNew, DefaultToInstanced, ClassGroup = "DungeonGenerator")
class DUNGEONGENERATOR_API UDungeonEnvironmentData : public UObject
{
	GENERATED_BODY()

};
