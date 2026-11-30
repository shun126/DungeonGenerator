# Reading the Generated Layout

This page explains how to read the rooms, corridors, and gates of a generated dungeon from Blueprint or C++.  
You read them through the **layout snapshot** (`UDungeonLayoutSnapshot`). It is available in both the open-source version and the Epic/Fab version.

## Goal
- Find out which room the player is in, or where along which corridor
- Find the route from the start to the goal and use it for hints or navigation
- Find rooms by role, such as the boss room or treasure rooms
- Export the result to JSON and check it with your own tools

## How it works
The snapshot is a read-only summary of the generated dungeon. It holds three kinds of data.

| Data | Contents |
| --- | --- |
| Rooms (`FDungeonLayoutRoom`) | The same room information the Room Sensor receives (`Info`), the grid range, the floor, and the connections that reach the room |
| Connections (`FDungeonLayoutConnection`) | The corridor between two rooms (`RoomA` and `RoomB`): whether it is on the main path, whether it is locked, whether it has stairs or slopes, and its Zone |
| Gates (`FDungeonLayoutGate`) | The opening where a room meets a corridor: its location, direction, and lock |

Rooms are referred to by the number in `Info.Identifier`. Every query function takes or returns this number.

- Every player's machine builds the same snapshot from the same seed, so nothing is sent over the network.
- Coordinates are kept on the grid and converted to world space when you ask. If you move the dungeon after generating it, the locations are still correct.

## Getting the snapshot
1. Use the Dungeon Generate Actor's **On Generation Success** event.
2. Call **Get Layout Snapshot** there and store the result in a variable.
3. Clear the variable in the Dungeon Generate Actor's **On Layout Invalidated** event.

The snapshot can be used from `On Generation Success` until `On Layout Invalidated`. Disposing or regenerating the dungeon calls `On Layout Invalidated`, and the old snapshot can no longer be used. Check it with **Is Valid Snapshot**.

## What you can look up

### The whole dungeon
| Function | Returns |
| --- | --- |
| `Get Rooms` / `Get Connections` / `Get Gates` | Every room, connection, and gate |
| `Get Start Room Identifier` / `Get Goal Room Identifier` | The numbers of the start and goal rooms |
| `Get Seed` | The seed that generated the dungeon. After a retried generation, this is the seed of the attempt that succeeded |

### Looking up a location
| Function | When to use it |
| --- | --- |
| `Find Room At` | Finds the room that contains a world location. Returns `false` in a corridor or outside the dungeon |
| `Find Connection At` | Finds the corridor that runs through a world location. `Out Progress` is `0` at `GateA` and `1` at `GateB` |

Gates lie inside rooms, so if the room should take priority, check `Find Room At` first and then use `Find Connection At`.

### Finding rooms and routes
| Function | When to use it |
| --- | --- |
| `Find Room` | Gets a room's information from its number |
| `Get Rooms By Gameplay Role` | Finds rooms with a role such as Boss or Treasure |
| `Get Rooms By Zone` | Finds the rooms in a Zone. Pass `-1` (INDEX_NONE) to get the rooms that matched no Zone |
| `Get Connected Rooms` | Finds the rooms directly connected to a room |
| `Find Room Path` | Finds the route between two rooms that passes through the fewest connections. The result starts with the departure room and ends with the destination room |
| `Get Connection Cells` | Returns the floor centers of the cells a corridor runs through, from `GateA` to `GateB`. Use it to place things along a corridor |
| `Grid To World` | Converts a grid coordinate to the world location of the floor center of that cell |

Turn on `Respect Locks` in `Get Connected Rooms` and `Find Room Path` to treat locked connections as closed. Use it to guide a player without the key only to the places they can reach now.

## Example: showing the route to the goal
1. Call `Get Layout Snapshot` in `On Generation Success` and store it in a variable.
2. Call `Find Room At` with the player's location to get the number of the current room.
3. Pass the current room's number and `Get Goal Room Identifier` to `Find Room Path`.
4. Look up each returned room number with `Find Room`, then mark it on the minimap or show an arrow.

In C++:

```cpp
if (const UDungeonLayoutSnapshot* Snapshot = DungeonGenerateActor->GetLayoutSnapshot())
{
	FDungeonLayoutRoom CurrentRoom;
	if (Snapshot->FindRoomAt(PlayerLocation, CurrentRoom))
	{
		TArray<int32> RoomPath;
		const bool bRespectLocks = true;
		Snapshot->FindRoomPath(CurrentRoom.Info.Identifier, Snapshot->GetGoalRoomIdentifier(), bRespectLocks, RoomPath);
	}
}
```

## Exporting to JSON
With a generated dungeon in the editor, enter this in the console:

```
DungeonGenerator.ExportLayoutJson
```

- For each generated dungeon in the world, `Saved/DungeonGenerator/Layout/Layout_<actor name>_<seed>.json` is written.
- To write somewhere else, add the directory after the command, such as `DungeonGenerator.ExportLayoutJson "D:/Output"`.
- Corridor cells are not written. Get them with `Get Connection Cells` when you need them.
- The command is editor-only. It is not available in a packaged game.

## Notes
- The snapshot is read-only. Changing its values does not change the dungeon.
- A connection's `Identifier` is the same on every machine for the same seed, but it can change between plugin versions. Do not store it in save data.
- Corridors that were given up during generation are not included in the connections.
- `Get Grid CRC32` is a checksum of the grid only. It does not include interiors, fixtures, or gameplay roles.

## Related Pages
- [ADungeonGenerateActor.en.md](./ADungeonGenerateActor.en.md)
- [ADungeonRoomSensorBase.en.md](./ADungeonRoomSensorBase.en.md)
- [GenerateMinimapTexture.en.md](./GenerateMinimapTexture.en.md)
- [ApplyMissionGraph.en.md](./ApplyMissionGraph.en.md)
