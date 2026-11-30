/**
 * @author      Shun Moriya
 * @copyright   2026- Shun Moriya
 * All Rights Reserved.
 */

#pragma once
#include "Environment/DungeonEnvironmentData.h"
#include <GameFramework/Actor.h>
#include "DungeonSampleAirflow.generated.h"

class UInstancedStaticMeshComponent;

/**
 * Airflow blended along the aisle for the environment sample.
 * 環境サンプルの通路に沿って合成する風の強さです。
 */
UCLASS(Blueprintable)
class DUNGEONGENERATOR_API UDungeonSampleAirflowData : public UDungeonEnvironmentData
{
	GENERATED_BODY()

};

/**
 * Shows the first local player's blended airflow using dust motes around the camera.
 * 最初のローカルプレイヤーのカメラの周囲に埃を表示し、合成した風の強さを表現します。
 */
UCLASS()
class DUNGEONGENERATOR_API ADungeonSampleAirborneDust : public AActor
{
	GENERATED_BODY()

};
