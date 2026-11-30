/**
 * @author      Shun Moriya
 * @copyright   2026- Shun Moriya
 * All Rights Reserved.
 */

#pragma once
#include "Helper/DungeonDirection.h"
#include "Mission/DungeonRoomProps.h"
#include "Parameter/DungeonLayoutEnums.h"
#include "SubActor/DungeonGeneratedRoomInfo.h"
#include <CoreMinimal.h>
#include <UObject/Object.h>
#include <functional>
#include "DungeonLayoutSnapshot.generated.h"

class ADungeonGenerateBase;

namespace dungeon
{
	class Generator;
	class Room;
}

/**
 * One room of a generated dungeon layout.
 * 生成したダンジョンのレイアウトに含まれる1つの部屋です。
 */
USTRUCT(BlueprintType)
struct DUNGEONGENERATOR_API FDungeonLayoutRoom
{
	GENERATED_BODY()

	/**
	 * Generated room information, identical to what the room sensor receives.
	 * ルームセンサーが受け取るものと同じ、生成された部屋の情報です。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Generated room information, identical to what the room sensor receives. Info.Identifier identifies the room in every query of the layout snapshot."))
	FDungeonGeneratedRoomInfo Info;

	/**
	 * Inclusive minimum grid coordinate of the room.
	 * 部屋のグリッド座標の最小値です（この値を含みます）。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Inclusive minimum grid coordinate of the room."))
	FIntVector GridMin = FIntVector::ZeroValue;

	/**
	 * Exclusive maximum grid coordinate of the room.
	 * 部屋のグリッド座標の最大値です（この値を含みません）。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Exclusive maximum grid coordinate of the room."))
	FIntVector GridMax = FIntVector::ZeroValue;

	/**
	 * Floor index of the room, counted from the lowest floor.
	 * 一番下の階から数えた、部屋の階の番号です。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Floor index of the room, counted from the lowest floor."))
	int32 Floor = 0;

	/**
	 * Indices into the snapshot's connection array for every connection that reaches this room.
	 * この部屋に届くすべての接続の、スナップショットの接続配列での添字です。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Indices into the snapshot's connection array for every connection that reaches this room."))
	TArray<int32> Connections;
};

/**
 * Opening in a room wall where an aisle meets the room.
 * Unlocked aisles may share a gate, so one gate can belong to several connections.
 * 通路が部屋に接する、部屋の壁の開口部です。
 * 施錠されない通路は門を共有できるため、1つの門が複数の接続に属する事があります。
 */
USTRUCT(BlueprintType)
struct DUNGEONGENERATOR_API FDungeonLayoutGate
{
	GENERATED_BODY()

	/**
	 * Identifier of the room the gate belongs to.
	 * 門が属する部屋の識別子です。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Identifier of the room the gate belongs to."))
	int32 RoomIdentifier = INDEX_NONE;

	/**
	 * Grid coordinate of the gate.
	 * 門のグリッド座標です。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Grid coordinate of the gate."))
	FIntVector GridLocation = FIntVector::ZeroValue;

	/**
	 * Direction from the room toward the aisle.
	 * 部屋から通路へ向かう方向です。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Direction from the room toward the aisle."))
	EDungeonDirection Direction = EDungeonDirection::North;

	/**
	 * Lock written on the gate. Only the room that holds a locked door has a lock here.
	 * 門に書かれた鍵です。鍵付きの扉を持つ部屋の門にだけ鍵があります。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Lock written on the gate. Only the room that holds a locked door has a lock here."))
	EDungeonRoomProps Props = EDungeonRoomProps::None;
};

/**
 * Aisle that connects two rooms. Aisles that were given up during generation are not included.
 * 2つの部屋をつなぐ通路です。生成中に諦めた通路は含まれません。
 */
USTRUCT(BlueprintType)
struct DUNGEONGENERATOR_API FDungeonLayoutConnection
{
	GENERATED_BODY()

	/**
	 * Identifier of the connection. It is the same on every peer for the same seed, but it is not stable across plugin versions.
	 * 接続の識別子です。同じシードなら全ピアで一致しますが、プラグインの版をまたいでは一致しません。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Identifier of the connection. It is the same on every peer for the same seed, but it is not stable across plugin versions, so do not store it in save data."))
	int32 Identifier = INDEX_NONE;

	/**
	 * Room where the aisle route starts. GateA belongs to this room.
	 * 通路の経路が始まる部屋です。GateAはこの部屋に属します。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Room where the aisle route starts. GateA belongs to this room."))
	int32 RoomA = INDEX_NONE;

	/**
	 * Room where the aisle route ends. GateB belongs to this room.
	 * 通路の経路が終わる部屋です。GateBはこの部屋に属します。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Room where the aisle route ends. GateB belongs to this room."))
	int32 RoomB = INDEX_NONE;

	/**
	 * Index into the snapshot's gate array for the gate in RoomA, or INDEX_NONE when it could not be identified.
	 * RoomAの門の、スナップショットの門配列での添字です。特定できなかった場合はINDEX_NONEです。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Index into the snapshot's gate array for the gate in RoomA, or INDEX_NONE when it could not be identified."))
	int32 GateA = INDEX_NONE;

	/**
	 * Index into the snapshot's gate array for the gate in RoomB, or INDEX_NONE when it could not be identified.
	 * RoomBの門の、スナップショットの門配列での添字です。特定できなかった場合はINDEX_NONEです。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Index into the snapshot's gate array for the gate in RoomB, or INDEX_NONE when it could not be identified."))
	int32 GateB = INDEX_NONE;

	/**
	 * Role of the aisle in the route structure.
	 * 経路の構造の中での通路の役割です。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Role of the aisle in the route structure."))
	EDungeonAislePurpose Purpose = EDungeonAislePurpose::MainPath;

	/**
	 * Whether the aisle is part of the main route from start to goal.
	 * 通路がスタートからゴールまでの主経路に含まれるかを示します。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Whether the aisle is part of the main route from start to goal."))
	bool bMainPath = false;

	/**
	 * Lock that closes this connection until it is opened.
	 * 開けるまでこの接続を閉じている鍵です。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Lock that closes this connection until it is opened."))
	EDungeonRoomProps Lock = EDungeonRoomProps::None;

	/**
	 * Room that holds the locked door, or INDEX_NONE when the connection is not locked.
	 * From this room the corridor lies behind the door; from the other room it lies in front of the door.
	 * 鍵付きの扉を持つ部屋です。施錠されていなければINDEX_NONEです。
	 * この部屋から見ると通路は扉の向こう側にあり、反対側の部屋から見ると扉の手前側にあります。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Room that holds the locked door, or INDEX_NONE when the connection is not locked. From this room the corridor lies behind the door; from the other room it lies in front of the door."))
	int32 DoorRoomIdentifier = INDEX_NONE;

	/**
	 * Whether the aisle route contains slopes or a stairwell.
	 * 通路の経路にスロープや階段室が含まれるかを示します。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Whether the aisle route contains slopes or a stairwell."))
	bool bHasStairs = false;

	/**
	 * Zone index of the aisle. An aisle takes the zone of its deeper room.
	 * 通路のZoneの番号です。通路は深い方の部屋のZoneを使います。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Zone index of the aisle. An aisle takes the zone of its deeper room, or INDEX_NONE when no zone matches."))
	int32 ZoneIndex = INDEX_NONE;
};

/**
 * Read-only description of a generated dungeon: rooms, the connections between them, and their gates.
 * Every peer builds the same snapshot from the replicated seed, so it is never replicated.
 * It is available from OnGenerationSuccess until OnLayoutInvalidated is broadcast.
 * Coordinates are kept on the grid and converted to world space on query, so the snapshot stays correct
 * when the generated dungeon is moved afterwards.
 *
 * 生成したダンジョンを読み取り専用で表すデータで、部屋と部屋同士の接続、門を持ちます。
 * 各ピアは複製された乱数の種から同じスナップショットを作るため、レプリケーションはしません。
 * OnGenerationSuccessからOnLayoutInvalidatedが通知されるまで使用できます。
 * 座標はグリッドで保持し、問い合わせの時にワールド座標へ変換するため、
 * 生成後にダンジョンが移動しても正しい値を返します。
 */
UCLASS(BlueprintType, ClassGroup = "DungeonGenerator")
class DUNGEONGENERATOR_API UDungeonLayoutSnapshot : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * Schema version of the snapshot. Increased whenever a field changes meaning or is removed.
	 * スナップショットの形式の版です。項目の意味を変える時や削除する時に上げます。
	 */
	static constexpr int32 CurrentSchemaVersion = 1;

	/**
	 * Returns whether the snapshot describes a dungeon that still exists.
	 * スナップショットが、まだ存在するダンジョンを表しているかを返します。
	 */
	UFUNCTION(BlueprintPure, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns whether the snapshot describes a dungeon that still exists. It becomes false when OnLayoutInvalidated is broadcast."))
	bool IsValidSnapshot() const noexcept;

	/**
	 * Returns the schema version of the snapshot.
	 * スナップショットの形式の版を返します。
	 */
	UFUNCTION(BlueprintPure, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns the schema version of the snapshot."))
	int32 GetSchemaVersion() const noexcept;

	/**
	 * Returns the random seed that generated the dungeon.
	 * ダンジョンを生成した乱数の種を返します。
	 */
	UFUNCTION(BlueprintPure, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns the random seed that generated the dungeon. After a retried generation this is the seed of the attempt that succeeded."))
	int32 GetSeed() const noexcept;

	/**
	 * Returns the CRC32 of the generated grid as a signed bit pattern.
	 * 生成されたグリッドのCRC32を、符号付き整数のビット列として返します。
	 */
	UFUNCTION(BlueprintPure, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns the CRC32 of the generated grid as a signed bit pattern. It covers the grid only; interiors, fixtures and gameplay roles are not included."))
	int32 GetGridCRC32() const noexcept;

	/**
	 * Returns the identifier of the start room.
	 * スタート部屋の識別子を返します。
	 */
	UFUNCTION(BlueprintPure, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns the identifier of the start room, or INDEX_NONE when it is not available."))
	int32 GetStartRoomIdentifier() const noexcept;

	/**
	 * Returns the identifier of the goal room.
	 * ゴール部屋の識別子を返します。
	 */
	UFUNCTION(BlueprintPure, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns the identifier of the goal room, or INDEX_NONE when it is not available."))
	int32 GetGoalRoomIdentifier() const noexcept;

	/**
	 * Returns every room.
	 * すべての部屋を返します。
	 */
	UFUNCTION(BlueprintPure, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns every room."))
	const TArray<FDungeonLayoutRoom>& GetRooms() const noexcept;

	/**
	 * Returns every connection.
	 * すべての接続を返します。
	 */
	UFUNCTION(BlueprintPure, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns every connection. Aisles that were given up during generation are not included."))
	const TArray<FDungeonLayoutConnection>& GetConnections() const noexcept;

	/**
	 * Returns every gate.
	 * すべての門を返します。
	 */
	UFUNCTION(BlueprintPure, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns every gate."))
	const TArray<FDungeonLayoutGate>& GetGates() const noexcept;

	/**
	 * Finds a room by its identifier.
	 * 識別子で部屋を探します。
	 */
	UFUNCTION(BlueprintCallable, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Finds a room by its identifier. Returns false when no room has that identifier."))
	bool FindRoom(const int32 RoomIdentifier, FDungeonLayoutRoom& OutRoom) const;

	/**
	 * Finds the room that contains a world location.
	 * ワールド座標を含む部屋を探します。
	 */
	UFUNCTION(BlueprintCallable, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Finds the room that contains a world location. Returns false when the location is in an aisle or outside the dungeon."))
	bool FindRoomAt(const FVector& WorldLocation, FDungeonLayoutRoom& OutRoom) const;

	/**
	 * Finds the connection whose route runs through a world location, and how far along the route the location is.
	 * ワールド座標を経路が通る接続と、その位置が経路のどこにあるかを探します。
	 */
	UFUNCTION(BlueprintCallable, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Finds the connection whose route runs through a world location. OutProgress is 0 at GateA and 1 at GateB. Where several aisles share a cell, the connection whose nearest gate is closest is chosen. Returns false when no route runs through the location. Gates lie inside rooms, so check FindRoomAt first when a room should take priority."))
	bool FindConnectionAt(const FVector& WorldLocation, FDungeonLayoutConnection& OutConnection, float& OutProgress) const;

	/**
	 * Returns the identifiers of the rooms directly connected to a room.
	 * 部屋と直接つながっている部屋の識別子を返します。
	 */
	UFUNCTION(BlueprintCallable, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns the identifiers of the rooms directly connected to a room. When bRespectLocks is true, locked connections are treated as closed."))
	TArray<int32> GetConnectedRooms(const int32 RoomIdentifier, const bool bRespectLocks) const;

	/**
	 * Returns the identifiers of the rooms that have a gameplay role.
	 * ゲームプレイの役割を持つ部屋の識別子を返します。
	 */
	UFUNCTION(BlueprintCallable, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns the identifiers of the rooms that have a gameplay role."))
	TArray<int32> GetRoomsByGameplayRole(const EDungeonRoomGameplayRole Role) const;

	/**
	 * Returns the identifiers of the rooms in a zone.
	 * Zoneに属する部屋の識別子を返します。
	 */
	UFUNCTION(BlueprintCallable, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns the identifiers of the rooms in a zone. Pass INDEX_NONE to get the rooms that matched no zone."))
	TArray<int32> GetRoomsByZone(const int32 ZoneIndex) const;

	/**
	 * Finds the shortest route between two rooms on the room graph.
	 * 部屋のグラフ上で、2つの部屋の間の最短経路を探します。
	 */
	UFUNCTION(BlueprintCallable, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Finds the route with the fewest connections between two rooms. OutRoomPath starts with FromRoom and ends with ToRoom. When bRespectLocks is true, locked connections are treated as closed. Returns false when the rooms are not connected."))
	bool FindRoomPath(const int32 FromRoom, const int32 ToRoom, const bool bRespectLocks, TArray<int32>& OutRoomPath) const;

	/**
	 * Returns the world locations of the cells a connection runs through, from GateA to GateB.
	 * 接続が通るセルのワールド座標を、GateAからGateBの順に返します。
	 */
	UFUNCTION(BlueprintCallable, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Returns the world locations of the floor centers of the cells a connection runs through, from GateA to GateB. Returns false when no connection has that identifier."))
	bool GetConnectionCells(const int32 ConnectionIdentifier, TArray<FVector>& OutWorldLocations) const;

	/**
	 * Converts a grid coordinate to the world location of the floor center of that cell.
	 * グリッド座標を、そのセルの床の中心のワールド座標に変換します。
	 */
	UFUNCTION(BlueprintPure, Category = "DungeonGenerator|Layout", meta = (ToolTip = "Converts a grid coordinate to the world location of the floor center of that cell."))
	FVector GridToWorld(const FIntVector& GridLocation) const;

private:
	/*
	 * Builds the snapshot from the core generator. Called by ADungeonGenerateBase once generation has succeeded.
	 * Core のジェネレーターからスナップショットを作ります。生成の成功後にADungeonGenerateBaseが呼び出します。
	 */
	void Build(
		const AActor& owner,
		const dungeon::Generator& generator,
		const FVector& gridSize,
		int32 seed,
		uint32 gridCrc32,
		const std::function<FDungeonGeneratedRoomInfo(const dungeon::Room&)>& makeRoomInfo);

	/*
	 * Marks the snapshot as describing a dungeon that no longer exists and releases its data.
	 * スナップショットを、もう存在しないダンジョンを表すものとして印を付け、データを解放します。
	 */
	void Invalidate() noexcept;

	/*
	 * Converts a world location to a grid coordinate.
	 * ワールド座標をグリッド座標に変換します。
	 */
	FIntVector WorldToGrid(const FVector& worldLocation) const;

	/*
	 * Returns the room index for an identifier, or INDEX_NONE.
	 * 識別子に対応する部屋の添字を返します。無ければINDEX_NONEです。
	 */
	int32 FindRoomIndex(const int32 roomIdentifier) const noexcept;

	/**
	 * Schema version written when the snapshot was built.
	 * スナップショットを作った時の形式の版です。
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "DungeonGenerator|Layout")
	int32 SchemaVersion = CurrentSchemaVersion;

	/**
	 * Random seed that generated the dungeon.
	 * ダンジョンを生成した乱数の種です。
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "DungeonGenerator|Layout")
	int32 Seed = 0;

	/**
	 * CRC32 of the generated grid as a signed bit pattern.
	 * 生成されたグリッドのCRC32を、符号付き整数のビット列で保持します。
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "DungeonGenerator|Layout")
	int32 GridCRC32 = 0;

	/**
	 * Identifier of the start room.
	 * スタート部屋の識別子です。
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "DungeonGenerator|Layout")
	int32 StartRoomIdentifier = INDEX_NONE;

	/**
	 * Identifier of the goal room.
	 * ゴール部屋の識別子です。
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "DungeonGenerator|Layout")
	int32 GoalRoomIdentifier = INDEX_NONE;

	/**
	 * Size of one grid cell in centimeters.
	 * 1グリッドの大きさ（センチメートル）です。
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "DungeonGenerator|Layout")
	FVector GridSize = FVector::ZeroVector;

	/**
	 * Every room.
	 * すべての部屋です。
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "DungeonGenerator|Layout")
	TArray<FDungeonLayoutRoom> Rooms;

	/**
	 * Every connection.
	 * すべての接続です。
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "DungeonGenerator|Layout")
	TArray<FDungeonLayoutConnection> Connections;

	/**
	 * Every gate.
	 * すべての門です。
	 */
	UPROPERTY(VisibleInstanceOnly, Category = "DungeonGenerator|Layout")
	TArray<FDungeonLayoutGate> Gates;

	/**
	 * Grid cells of each connection, from GateA to GateB, in the same order as Connections.
	 * Copied from the core route when the snapshot is built; a dungeon has only a few hundred of them.
	 * 接続ごとのグリッドのセルで、GateAからGateBの順に、Connectionsと同じ並びで持ちます。
	 * スナップショットを作る時にCoreの経路から写します。1つのダンジョンで数百セル程度です。
	 */
	TArray<TArray<FIntVector>> mConnectionCells;

	/**
	 * For each grid cell on a route, the connection index (X) and the cell index along that route (Y).
	 * A cell shared by several aisles has several entries.
	 * 経路上のグリッドのセルごとの、接続の添字（X）とその経路上のセルの添字（Y）です。
	 * 複数の通路が共有するセルは複数の要素を持ちます。
	 */
	TMap<FIntVector, TArray<FIntPoint>> mConnectionsByCell;

	/**
	 * Generator actor whose location anchors the grid in world space.
	 * グリッドのワールド座標の基準となる生成アクターです。
	 */
	TWeakObjectPtr<const AActor> mOwner;

	/**
	 * Whether the snapshot still describes an existing dungeon.
	 * スナップショットがまだ存在するダンジョンを表しているかを示します。
	 */
	bool mValid = false;

	friend class ADungeonGenerateBase;
};
