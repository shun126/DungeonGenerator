/**
 * @author      Shun Moriya
 * @copyright   2026- Shun Moriya
 * All Rights Reserved.
 */

#include "Layout/DungeonLayoutSnapshot.h"
#include "Core/Generator.h"
#include "Core/Helper/Direction.h"
#include "Core/Math/Point.h"
#include "Core/PathGeneration/PathFinder.h"
#include "Core/RoomGeneration/Aisle.h"
#include "Core/RoomGeneration/Room.h"
#include "Core/Voxelization/Grid.h"
#include "Core/Voxelization/Voxel.h"
#include <GameFramework/Actor.h>

namespace
{
	/*
	 * Converts a horizontal step between two neighbouring cells to a direction.
	 * Returns the fallback when the step is not one horizontal cell.
	 * 隣り合う2つのセルの間の水平の一歩を方向に変換します。
	 * 水平に1セル分の一歩でなければ、代わりの値を返します。
	 */
	EDungeonDirection ToHorizontalDirection(const FIntVector& step, const EDungeonDirection fallback) noexcept
	{
		for (uint8 index = 0; index < 4; ++index)
		{
			const FIntVector& vector = dungeon::Direction::GetVector(static_cast<dungeon::Direction::Index>(index));
			if (vector.X == step.X && vector.Y == step.Y)
				return static_cast<EDungeonDirection>(index);
		}
		return fallback;
	}

	/*
	 * Returns the room identifier stored in a grid as a signed integer.
	 * グリッドに格納された部屋の識別子を、符号付き整数で返します。
	 */
	int32 GetGridOwner(const dungeon::Grid& grid) noexcept
	{
		return static_cast<int32>(static_cast<dungeon::Identifier::IdentifierType>(grid.GetIdentifier()));
	}

	/*
	 * Finds or adds the gate at one end of an aisle route and returns its index.
	 * When the aisle shares the gate of a neighbouring aisle, the route ends on the room floor next to that gate,
	 * so the neighbouring gate of the same room is used instead.
	 * 通路の経路の一端にある門を探すか追加し、その添字を返します。
	 * 隣の通路の門を共有する通路は、その門の隣の部屋の床で経路が終わるため、同じ部屋の隣の門を代わりに使います。
	 */
	int32 FindOrAddGate(
		TArray<FDungeonLayoutGate>& gates,
		TMap<FIntVector, int32>& gateIndexByLocation,
		const dungeon::Generator& generator,
		const FIntVector& endLocation,
		const FIntVector& innerLocation,
		const int32 roomIdentifier)
	{
		FIntVector gateLocation = endLocation;
		const dungeon::Grid* gateGrid = &generator.GetGrid(gateLocation);
		if (gateGrid->IsKindOfGateType() == false)
		{
			gateGrid = nullptr;
			for (uint8 index = 0; index < 4; ++index)
			{
				const FIntVector neighbour = endLocation + dungeon::Direction::GetVector(static_cast<dungeon::Direction::Index>(index));
				const dungeon::Grid& neighbourGrid = generator.GetGrid(neighbour);
				if (neighbourGrid.IsKindOfGateType() && GetGridOwner(neighbourGrid) == roomIdentifier)
				{
					gateLocation = neighbour;
					gateGrid = &neighbourGrid;
					break;
				}
			}
			if (gateGrid == nullptr)
				return INDEX_NONE;
		}

		if (const int32* existingGateIndex = gateIndexByLocation.Find(gateLocation))
			return *existingGateIndex;

		FDungeonLayoutGate& gate = gates.AddDefaulted_GetRef();
		gate.RoomIdentifier = roomIdentifier;
		gate.GridLocation = gateLocation;
		gate.Direction = ToHorizontalDirection(innerLocation - endLocation, static_cast<EDungeonDirection>(gateGrid->GetDirection().Get()));
		gate.Props = static_cast<EDungeonRoomProps>(gateGrid->GetProps());
		const int32 gateIndex = gates.Num() - 1;
		gateIndexByLocation.Add(gateLocation, gateIndex);
		return gateIndex;
	}
}

bool UDungeonLayoutSnapshot::IsValidSnapshot() const noexcept
{
	return mValid;
}

int32 UDungeonLayoutSnapshot::GetSchemaVersion() const noexcept
{
	return SchemaVersion;
}

int32 UDungeonLayoutSnapshot::GetSeed() const noexcept
{
	return Seed;
}

int32 UDungeonLayoutSnapshot::GetGridCRC32() const noexcept
{
	return GridCRC32;
}

int32 UDungeonLayoutSnapshot::GetStartRoomIdentifier() const noexcept
{
	return StartRoomIdentifier;
}

int32 UDungeonLayoutSnapshot::GetGoalRoomIdentifier() const noexcept
{
	return GoalRoomIdentifier;
}

const TArray<FDungeonLayoutRoom>& UDungeonLayoutSnapshot::GetRooms() const noexcept
{
	return Rooms;
}

const TArray<FDungeonLayoutConnection>& UDungeonLayoutSnapshot::GetConnections() const noexcept
{
	return Connections;
}

const TArray<FDungeonLayoutGate>& UDungeonLayoutSnapshot::GetGates() const noexcept
{
	return Gates;
}

bool UDungeonLayoutSnapshot::FindRoom(const int32 RoomIdentifier, FDungeonLayoutRoom& OutRoom) const
{
	const int32 roomIndex = FindRoomIndex(RoomIdentifier);
	if (roomIndex == INDEX_NONE)
		return false;
	OutRoom = Rooms[roomIndex];
	return true;
}

bool UDungeonLayoutSnapshot::FindRoomAt(const FVector& WorldLocation, FDungeonLayoutRoom& OutRoom) const
{
	if (mValid == false)
		return false;

	const FIntVector gridLocation = WorldToGrid(WorldLocation);
	for (const FDungeonLayoutRoom& room : Rooms)
	{
		if (room.GridMin.X <= gridLocation.X && gridLocation.X < room.GridMax.X &&
			room.GridMin.Y <= gridLocation.Y && gridLocation.Y < room.GridMax.Y &&
			room.GridMin.Z <= gridLocation.Z && gridLocation.Z < room.GridMax.Z)
		{
			OutRoom = room;
			return true;
		}
	}
	return false;
}

bool UDungeonLayoutSnapshot::FindConnectionAt(const FVector& WorldLocation, FDungeonLayoutConnection& OutConnection, float& OutProgress) const
{
	if (mValid == false)
		return false;

	// A location on a slope can lie in the cell above the route cell, so the cell below is tried after the exact one.
	// スロープ上の位置は経路のセルの1つ上のセルに入る事があるため、そのセルの後に下のセルも調べます。
	const FIntVector gridLocation = WorldToGrid(WorldLocation);
	for (const FIntVector& cell : { gridLocation, gridLocation - FIntVector(0, 0, 1) })
	{
		const TArray<FIntPoint>* candidates = mConnectionsByCell.Find(cell);
		if (candidates == nullptr || candidates->IsEmpty())
			continue;

		// Where aisles share a cell, prefer the one whose nearest gate is closest. Ties keep the first connection.
		// 通路がセルを共有する場合は、最寄りの門が最も近いものを選びます。同じなら先の接続のままです。
		FIntPoint best = (*candidates)[0];
		int32 bestDistance = MAX_int32;
		for (const FIntPoint& candidate : *candidates)
		{
			const int32 lastCellIndex = mConnectionCells[candidate.X].Num() - 1;
			const int32 distance = FMath::Min(candidate.Y, lastCellIndex - candidate.Y);
			if (distance < bestDistance)
			{
				best = candidate;
				bestDistance = distance;
			}
		}

		const int32 lastCellIndex = mConnectionCells[best.X].Num() - 1;
		OutConnection = Connections[best.X];
		OutProgress = lastCellIndex > 0 ? static_cast<float>(best.Y) / static_cast<float>(lastCellIndex) : 0.f;
		return true;
	}
	return false;
}

TArray<int32> UDungeonLayoutSnapshot::GetConnectedRooms(const int32 RoomIdentifier, const bool bRespectLocks) const
{
	TArray<int32> connectedRooms;
	const int32 roomIndex = FindRoomIndex(RoomIdentifier);
	if (roomIndex == INDEX_NONE)
		return connectedRooms;

	for (const int32 connectionIndex : Rooms[roomIndex].Connections)
	{
		const FDungeonLayoutConnection& connection = Connections[connectionIndex];
		if (bRespectLocks && connection.Lock != EDungeonRoomProps::None)
			continue;
		connectedRooms.AddUnique(connection.RoomA == RoomIdentifier ? connection.RoomB : connection.RoomA);
	}
	return connectedRooms;
}

TArray<int32> UDungeonLayoutSnapshot::GetRoomsByGameplayRole(const EDungeonRoomGameplayRole Role) const
{
	TArray<int32> rooms;
	for (const FDungeonLayoutRoom& room : Rooms)
	{
		if (room.Info.RoomGameplayRole == Role)
			rooms.Add(room.Info.Identifier);
	}
	return rooms;
}

TArray<int32> UDungeonLayoutSnapshot::GetRoomsByZone(const int32 ZoneIndex) const
{
	TArray<int32> rooms;
	for (const FDungeonLayoutRoom& room : Rooms)
	{
		if (room.Info.ZoneIndex == ZoneIndex)
			rooms.Add(room.Info.Identifier);
	}
	return rooms;
}

bool UDungeonLayoutSnapshot::FindRoomPath(const int32 FromRoom, const int32 ToRoom, const bool bRespectLocks, TArray<int32>& OutRoomPath) const
{
	OutRoomPath.Reset();
	if (FindRoomIndex(FromRoom) == INDEX_NONE || FindRoomIndex(ToRoom) == INDEX_NONE)
		return false;

	// Breadth-first search over the room graph, so the route has the fewest connections.
	// 部屋のグラフを幅優先で探索するため、経路は接続の数が最も少ないものになります。
	TMap<int32, int32> previousRoom;
	previousRoom.Add(FromRoom, INDEX_NONE);
	TArray<int32> pending;
	pending.Add(FromRoom);
	for (int32 head = 0; head < pending.Num() && previousRoom.Contains(ToRoom) == false; ++head)
	{
		const int32 room = pending[head];
		for (const int32 neighbour : GetConnectedRooms(room, bRespectLocks))
		{
			if (previousRoom.Contains(neighbour) == false)
			{
				previousRoom.Add(neighbour, room);
				pending.Add(neighbour);
			}
		}
	}

	if (previousRoom.Contains(ToRoom) == false)
		return false;

	for (int32 room = ToRoom; room != INDEX_NONE; room = previousRoom.FindChecked(room))
	{
		OutRoomPath.Insert(room, 0);
	}
	return true;
}

bool UDungeonLayoutSnapshot::GetConnectionCells(const int32 ConnectionIdentifier, TArray<FVector>& OutWorldLocations) const
{
	OutWorldLocations.Reset();
	const int32 connectionIndex = Connections.IndexOfByPredicate([ConnectionIdentifier](const FDungeonLayoutConnection& connection)
		{
			return connection.Identifier == ConnectionIdentifier;
		}
	);
	if (connectionIndex == INDEX_NONE || mConnectionCells.IsValidIndex(connectionIndex) == false)
		return false;

	OutWorldLocations.Reserve(mConnectionCells[connectionIndex].Num());
	for (const FIntVector& cell : mConnectionCells[connectionIndex])
	{
		OutWorldLocations.Add(GridToWorld(cell));
	}
	return true;
}

FVector UDungeonLayoutSnapshot::GridToWorld(const FIntVector& GridLocation) const
{
	const FVector origin = mOwner.IsValid() ? mOwner->GetActorLocation() : FVector::ZeroVector;
	return origin
		+ FVector(GridLocation) * GridSize
		+ FVector(GridSize.X * 0.5, GridSize.Y * 0.5, 0.0);
}

FIntVector UDungeonLayoutSnapshot::WorldToGrid(const FVector& worldLocation) const
{
	if (GridSize.X <= 0.0 || GridSize.Y <= 0.0 || GridSize.Z <= 0.0)
		return FIntVector(INDEX_NONE);

	const FVector origin = mOwner.IsValid() ? mOwner->GetActorLocation() : FVector::ZeroVector;
	const FVector local = (worldLocation - origin) / GridSize;
	return FIntVector(FMath::FloorToInt(local.X), FMath::FloorToInt(local.Y), FMath::FloorToInt(local.Z));
}

int32 UDungeonLayoutSnapshot::FindRoomIndex(const int32 roomIdentifier) const noexcept
{
	return Rooms.IndexOfByPredicate([roomIdentifier](const FDungeonLayoutRoom& room)
		{
			return room.Info.Identifier == roomIdentifier;
		}
	);
}

void UDungeonLayoutSnapshot::Build(
	const AActor& owner,
	const dungeon::Generator& generator,
	const FVector& gridSize,
	const int32 seed,
	const uint32 gridCrc32,
	const std::function<FDungeonGeneratedRoomInfo(const dungeon::Room&)>& makeRoomInfo)
{
	Invalidate();

	SchemaVersion = CurrentSchemaVersion;
	Seed = seed;
	GridCRC32 = static_cast<int32>(gridCrc32);
	GridSize = gridSize;
	mOwner = &owner;

	const auto roomIdentifierOf = [](const std::shared_ptr<const dungeon::Point>& point) -> int32
		{
			return point && point->GetOwnerRoom()
				? static_cast<int32>(static_cast<dungeon::Identifier::IdentifierType>(point->GetOwnerRoom()->GetIdentifier()))
				: INDEX_NONE;
		};
	StartRoomIdentifier = roomIdentifierOf(generator.GetStartPoint());
	GoalRoomIdentifier = roomIdentifierOf(generator.GetGoalPoint());

	generator.ForEach([this, &generator, &makeRoomInfo](const auto& room)
		{
			FDungeonLayoutRoom& layoutRoom = Rooms.AddDefaulted_GetRef();
			layoutRoom.Info = makeRoomInfo(*room);
			layoutRoom.GridMin = FIntVector(room->GetX(), room->GetY(), room->GetZ());
			layoutRoom.GridMax = FIntVector(room->GetRight(), room->GetBottom(), room->GetForeground());
			layoutRoom.Floor = static_cast<int32>(generator.FindFloor(room->GetZ()));
		}
	);

	const std::shared_ptr<dungeon::Voxel>& voxel = generator.GetVoxel();
	if (voxel)
	{
		TMap<FIntVector, int32> gateIndexByLocation;
		generator.EachAisle([this, &generator, &voxel, &gateIndexByLocation](const dungeon::Aisle& aisle)
			{
				// An abandoned aisle connects nothing, so it must not appear as a connection.
				// 諦めた通路は何も接続しないため、接続として出してはいけません。
				if (generator.IsAbandonedAisle(aisle))
					return true;

				const auto aisleIdentifier = static_cast<dungeon::Identifier::IdentifierType>(aisle.GetIdentifier());
				const dungeon::Voxel::AisleRoute* route = voxel->FindAisleRoute(aisleIdentifier);
				if (route == nullptr || route->mCells.size() < 2)
					return true;

				const int32 connectionIndex = Connections.Num();
				FDungeonLayoutConnection& connection = Connections.AddDefaulted_GetRef();
				connection.Identifier = static_cast<int32>(aisleIdentifier);
				connection.RoomA = static_cast<int32>(route->mStartRoomIdentifier);
				connection.RoomB = static_cast<int32>(route->mGoalRoomIdentifier);
				connection.Purpose = aisle.GetPurpose();
				connection.bMainPath = aisle.IsMain();
				connection.ZoneIndex = aisle.GetZoneIndex();
				if (aisle.IsUniqueLocked())
					connection.Lock = EDungeonRoomProps::UniqueLock;
				else if (aisle.IsLocked())
					connection.Lock = EDungeonRoomProps::Lock;
				if (connection.Lock != EDungeonRoomProps::None)
				{
					const auto doorRoom = voxel->FindLockedAisleDoorRoom(aisleIdentifier);
					connection.DoorRoomIdentifier = doorRoom == dungeon::Voxel::InvalidRoomIdentifier ? INDEX_NONE : static_cast<int32>(doorRoom);
				}

				TArray<FIntVector>& cells = mConnectionCells.AddDefaulted_GetRef();
				cells.Reserve(static_cast<int32>(route->mCells.size()));
				for (const dungeon::Voxel::AisleRouteCell& cell : route->mCells)
				{
					mConnectionsByCell.FindOrAdd(cell.mLocation).Add(FIntPoint(connectionIndex, cells.Num()));
					cells.Add(cell.mLocation);
					if (cell.mNodeType == dungeon::PathFinder::NodeType::Downstairs ||
						cell.mNodeType == dungeon::PathFinder::NodeType::Upstairs ||
						cell.mNodeType == dungeon::PathFinder::NodeType::Stairwell)
					{
						connection.bHasStairs = true;
					}
				}

				const size_t lastIndex = route->mCells.size() - 1;
				connection.GateA = FindOrAddGate(Gates, gateIndexByLocation, generator,
					route->mCells[0].mLocation, route->mCells[1].mLocation, connection.RoomA);
				connection.GateB = FindOrAddGate(Gates, gateIndexByLocation, generator,
					route->mCells[lastIndex].mLocation, route->mCells[lastIndex - 1].mLocation, connection.RoomB);

				for (const int32 roomIdentifier : { connection.RoomA, connection.RoomB })
				{
					const int32 roomIndex = FindRoomIndex(roomIdentifier);
					if (roomIndex != INDEX_NONE)
						Rooms[roomIndex].Connections.AddUnique(connectionIndex);
				}
				return true;
			}
		);
	}

	mValid = true;
}

void UDungeonLayoutSnapshot::Invalidate() noexcept
{
	mValid = false;
	StartRoomIdentifier = INDEX_NONE;
	GoalRoomIdentifier = INDEX_NONE;
	Rooms.Reset();
	Connections.Reset();
	Gates.Reset();
	mConnectionCells.Reset();
	mConnectionsByCell.Reset();
	mOwner.Reset();
}
