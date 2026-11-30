/**
 * @author      Shun Moriya
 * @copyright   2026- Shun Moriya
 * All Rights Reserved.
 */

#include "Debug/Debug.h"
#include "DungeonGenerateBase.h"
#include "Layout/DungeonLayoutSnapshot.h"
#include <EngineUtils.h>
#include <JsonObjectConverter.h>
#include <HAL/IConsoleManager.h>
#include <Misc/FileHelper.h>
#include <Misc/Paths.h>

namespace
{
	/*
	 * Writes the layout snapshot of every generated dungeon in the world to a JSON file.
	 * The optional argument is the output directory; the default is Saved/DungeonGenerator/Layout.
	 * The snapshot is written through reflection, so the file always follows the snapshot's fields and schema version.
	 * Route cells are not written; read them with GetConnectionCells.
	 *
	 * ワールド内の生成済みダンジョンすべてについて、レイアウトのスナップショットをJSONファイルへ書き出します。
	 * 省略可能な引数は出力先のディレクトリで、既定はSaved/DungeonGenerator/Layoutです。
	 * リフレクションで書き出すため、ファイルは常にスナップショットの項目と形式の版に従います。
	 * 経路のセルは書き出しません。GetConnectionCellsで取得して下さい。
	 */
	void ExportLayoutSnapshotJson(const TArray<FString>& arguments, UWorld* world)
	{
		if (world == nullptr)
		{
			DUNGEON_GENERATOR_EDITOR_WARNING(TEXT("DungeonGenerator.ExportLayoutJson: no world is available."));
			return;
		}

		// The console splits arguments at spaces and keeps quotes, so rejoin them and strip the quotes.
		// コンソールは引数を空白で区切り、引用符も残すため、結合し直してから引用符を外します。
		const FString outputDirectory = arguments.Num() > 0
			? FString::Join(arguments, TEXT(" ")).TrimQuotes()
			: FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("DungeonGenerator"), TEXT("Layout"));

		int32 exportedCount = 0;
		for (TActorIterator<ADungeonGenerateBase> generatorActor(world); generatorActor; ++generatorActor)
		{
			const UDungeonLayoutSnapshot* snapshot = generatorActor->GetLayoutSnapshot();
			if (snapshot == nullptr || snapshot->IsValidSnapshot() == false)
				continue;

			FString json;
			if (FJsonObjectConverter::UStructToJsonObjectString(UDungeonLayoutSnapshot::StaticClass(), snapshot, json) == false)
			{
				DUNGEON_GENERATOR_EDITOR_WARNING(TEXT("DungeonGenerator.ExportLayoutJson: failed to convert the snapshot of %s."), *generatorActor->GetName());
				continue;
			}

			const FString filePath = FPaths::Combine(outputDirectory, FString::Printf(TEXT("Layout_%s_%d.json"), *generatorActor->GetName(), snapshot->GetSeed()));
			if (FFileHelper::SaveStringToFile(json, *filePath, FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM) == false)
			{
				DUNGEON_GENERATOR_EDITOR_WARNING(TEXT("DungeonGenerator.ExportLayoutJson: failed to write %s."), *filePath);
				continue;
			}

			DUNGEON_GENERATOR_EDITOR_LOG(TEXT("DungeonGenerator.ExportLayoutJson: wrote %s."), *filePath);
			++exportedCount;
		}

		if (exportedCount == 0)
		{
			DUNGEON_GENERATOR_EDITOR_WARNING(TEXT("DungeonGenerator.ExportLayoutJson: no generated dungeon with a layout snapshot was found in %s."), *world->GetName());
		}
	}

	FAutoConsoleCommandWithWorldAndArgs ExportLayoutSnapshotJsonCommand(
		TEXT("DungeonGenerator.ExportLayoutJson"),
		TEXT("Writes the layout snapshot of every generated dungeon in the world to JSON. Optional argument: output directory (default: Saved/DungeonGenerator/Layout)."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&ExportLayoutSnapshotJson));
}
