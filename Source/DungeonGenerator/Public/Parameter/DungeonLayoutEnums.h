/**
 * @author      Shun Moriya
 * @copyright   2026- Shun Moriya
 * All Rights Reserved.
 */

#pragma once
#include <CoreMinimal.h>
#include "DungeonLayoutEnums.generated.h"

/**
 * Defines how generated rooms may use horizontal and vertical placement.
 * 生成される部屋を水平・垂直方向にどのように配置できるかを定義します。
 */
UENUM(BlueprintType)
enum class EDungeonFloorMode : uint8
{
	Free UMETA(DisplayName = "Free", ToolTip = "Place rooms without direction limits. Rooms may spread horizontally and vertically."),
	Flat UMETA(DisplayName = "Flat", ToolTip = "Place every room on the same floor height. Use this for a single-level dungeon."),
	Vertical UMETA(DisplayName = "Vertical", ToolTip = "Place rooms mainly upward and downward across floors."),
};

/**
 * Defines how the generated start room is selected.
 * 生成される開始部屋をどの基準で選ぶかを定義します。
 */
UENUM(BlueprintType)
enum class EDungeonStartLocationPolicy : uint8
{
	UseNorthernMost UMETA(DisplayName = "Use Northernmost", ToolTip = "Use the northernmost candidate as the start room."),
	UseEasternMost UMETA(DisplayName = "Use Easternmost", ToolTip = "Use the easternmost candidate as the start room."),
	UseWesternMost UMETA(DisplayName = "Use Westernmost", ToolTip = "Use the westernmost candidate as the start room."),
	UseSouthernMost UMETA(DisplayName = "Use Southernmost", ToolTip = "Use the southernmost candidate as the start room."),
	UseHighestPoint UMETA(DisplayName = "Use Highest Point", ToolTip = "Use the highest candidate as the start room."),
	UseLowestPoint UMETA(DisplayName = "Use Lowest Point", ToolTip = "Use the lowest candidate as the start room."),
	UseCentralPoint UMETA(DisplayName = "Use Central Point", ToolTip = "Use the central candidate as the start room."),
	UseMultiStart UMETA(DisplayName = "Use Multi Start", ToolTip = "Use multiple start rooms matched to PlayerStart actors. Keys And Locks progression does not support this option."),
};

/**
 * Defines how the generated goal room is selected.
 * 生成されるゴール部屋をどの基準で選ぶかを定義します。
 */
UENUM(BlueprintType)
enum class EDungeonGoalLocationPolicy : uint8
{
	UseNorthernMost UMETA(DisplayName = "Use Northernmost", ToolTip = "Use the northernmost candidate as the goal room."),
	UseEasternMost UMETA(DisplayName = "Use Easternmost", ToolTip = "Use the easternmost candidate as the goal room."),
	UseWesternMost UMETA(DisplayName = "Use Westernmost", ToolTip = "Use the westernmost candidate as the goal room."),
	UseSouthernMost UMETA(DisplayName = "Use Southernmost", ToolTip = "Use the southernmost candidate as the goal room."),
	UseHighestPoint UMETA(DisplayName = "Use Highest Point", ToolTip = "Use the highest candidate as the goal room."),
	UseLowestPoint UMETA(DisplayName = "Use Lowest Point", ToolTip = "Use the lowest candidate as the goal room."),
	UseCentralPoint UMETA(DisplayName = "Use Central Point", ToolTip = "Use the central candidate as the goal room."),
};

/**
 * Defines the intended progression model for generated routes.
 * 生成される経路の攻略進行モデルを定義します。
 */
UENUM(BlueprintType)
enum class EDungeonProgressionPolicy : uint8
{
	FreeExploration UMETA(DisplayName = "Free Exploration", ToolTip = "Create an open layout with loops, alternate routes, and optional side rooms."),
	StartToGoal UMETA(DisplayName = "Start To Goal", ToolTip = "Create a readable main route from the start room to the goal room."),
	KeysAndLocks UMETA(DisplayName = "Keys And Locks", ToolTip = "Create a solvable key-and-lock route where locked doors cannot be bypassed."),
	BossRoute UMETA(DisplayName = "Boss Route", ToolTip = "Create a main route that builds toward a boss room near the goal."),
	HubQuest UMETA(DisplayName = "Hub Quest", ToolTip = "Create a hub-centered layout with quest-like branches around an early hub room."),
};

/**
 * Defines how aisle ceiling height is selected.
 * 通路の天井高の選び方を定義します。
 */
UENUM(BlueprintType)
enum class EDungeonAisleCeilingHeightPolicy : uint8
{
	TwoGrids UMETA(DisplayName = "2 Grids", ToolTip = "Always use a two-grid ceiling height for aisles."),
	OneGrid UMETA(DisplayName = "Always 1 Grid", ToolTip = "Always use a one-grid ceiling height for aisles."),
	Random UMETA(DisplayName = "Random", ToolTip = "Randomly choose one-grid or two-grid ceiling height for aisles."),
	SIZE UMETA(Hidden, ToolTip = "Internal sentinel value."),
};

/**
 * Defines how often generated actors should appear.
 * 生成アクターの出現頻度を定義します。
 */
UENUM(BlueprintType)
enum class EDungeonFrequencyOfGeneration : uint8
{
	Normally UMETA(DisplayName = "Normally", ToolTip = "Generate with normal frequency."),
	Sometime UMETA(DisplayName = "Sometimes", ToolTip = "Generate occasionally but less than normal."),
	Occasionally UMETA(DisplayName = "Occasionally", ToolTip = "Generate with a moderate low frequency."),
	Rarely UMETA(DisplayName = "Rarely", ToolTip = "Generate infrequently."),
	AlmostNever UMETA(DisplayName = "Almost Never", ToolTip = "Generate only in exceptional cases."),
	Never UMETA(DisplayName = "Never", ToolTip = "Never generate."),
};

/**
 * Defines the route-structure role assigned to generated rooms.
 * 生成された部屋が経路構造上でどの役割を持つかを定義します。
 */
UENUM(BlueprintType)
enum class EDungeonRoomStructuralRole : uint8
{
	Start UMETA(DisplayName = "Start", ToolTip = "Starting room selected by progression settings."),
	Goal UMETA(DisplayName = "Goal", ToolTip = "Goal room selected by progression settings."),
	Hub UMETA(DisplayName = "Hub", ToolTip = "High-connectivity room used as a route hub."),
	Connector UMETA(DisplayName = "Connector", ToolTip = "Main-route room that connects larger route beats."),
	Branch UMETA(DisplayName = "Branch", ToolTip = "Optional side-route room that is not the start or goal."),
	DeadEnd UMETA(DisplayName = "Dead End", ToolTip = "Room with only one route connection, excluding start and goal rooms."),
};

/**
 * Defines the gameplay role assigned to generated rooms.
 * 生成された部屋でプレイヤーにどのような体験をさせるかを定義します。
 */
UENUM(BlueprintType)
enum class EDungeonRoomGameplayRole : uint8
{
	None UMETA(DisplayName = "None", ToolTip = "No special gameplay role is assigned to this room."),
	Combat UMETA(DisplayName = "Combat", ToolTip = "Use this room for enemy encounters or combat-focused events."),
	Treasure UMETA(DisplayName = "Treasure", ToolTip = "Use this room for rewards, loot, keys, or other pickups."),
	Puzzle UMETA(DisplayName = "Puzzle", ToolTip = "Use this room for switches, mechanisms, puzzles, or interaction challenges."),
	Rest UMETA(DisplayName = "Rest", ToolTip = "Use this room as a safe, low-pressure break between stronger encounters."),
	Boss UMETA(DisplayName = "Boss", ToolTip = "Use this room for a major encounter, usually assigned by Boss Route progression."),
	Secret UMETA(DisplayName = "Secret", ToolTip = "Use this room for hidden discoveries, optional rewards, or secret events."),
};

/**
 * Defines gameplay purposes assigned to generated aisles.
 * 生成された通路に割り当てるゲームプレイ上の目的を定義します。
 */
UENUM(BlueprintType)
enum class EDungeonAislePurpose : uint8
{
	MainPath UMETA(DisplayName = "Main Path", ToolTip = "Aisle on the main route from start to goal."),
	Branch UMETA(DisplayName = "Branch", ToolTip = "Aisle leading to an optional branch."),
	Loop UMETA(DisplayName = "Loop", ToolTip = "Aisle that creates an alternate route or loop."),
	Shortcut UMETA(DisplayName = "Shortcut", ToolTip = "Aisle that reconnects distant parts of the route."),
	Locked UMETA(DisplayName = "Locked", ToolTip = "Aisle intended for locked-door progression."),
	VerticalTransition UMETA(DisplayName = "Vertical Transition", ToolTip = "Aisle intended to move between floors."),
};
