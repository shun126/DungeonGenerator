# Dungeon Generator Tutorial Index

This directory collects beginner-oriented walkthroughs and per-asset/class reference pages for the plugin.
If you are new to the plugin, new to Unreal Engine, or not mainly an engineer, start with the "Read First" section in order.

If you want to build the visuals with your own meshes, reading the **mesh preparation page** right after `QuickStart` is usually the easiest path.

## Basic Data Relationships
The diagram below shows the minimum assets you usually create first, and where they are assigned.

```mermaid
graph TD;
    Level["Level"] --> GenerateActor["ADungeonGenerateActor"]
    GenerateActor --> Parameter["Generate parameter<br/>UDungeonGenerateParameter"]
    Parameter --> RoomMeshDb["Room Mesh Set Database"]
    Parameter --> AisleMeshDb["Aisle Mesh Set Database"]
    Parameter --> InteriorDb["Interior Database<br/>optional, Epic/Fab version"]
    Parameter --> SensorDb["Gameplay Room Sensor<br/>optional"]
    Parameter --> SubLevelDb["SubLevel Database<br/>optional, Epic/Fab version"]
    RoomMeshDb --> RoomVisuals["Room floors, walls, roofs, chandeliers"]
    AisleMeshDb --> AisleVisuals["Aisle floors, walls, roofs"]
    InteriorDb --> Decoration["Furniture, decoration, vegetation"]
    SensorDb --> Gameplay["Room-entry gameplay events"]
    SubLevelDb --> SpecialRooms["Hand-authored start, goal, or special rooms"]
```

## Read First
1. [QuickStart.en.md](./QuickStart.en.md)
   The shortest path to generating and previewing one dungeon.
2. [ADungeonGenerateActor.en.md](./ADungeonGenerateActor.en.md)
   The runtime actor you place in a level, including its role and main settings.
3. [UDungeonGenerateParameter.en.md](./UDungeonGenerateParameter.en.md)
   The central asset that controls layout, start position, and database references.

## Improve Visuals
- [PrepareMeshParts.en.md](./PrepareMeshParts.en.md)
  The starting point for using your own meshes. It explains the required floor, wall, and roof setup, when a slope is needed, and the correct orientation and pivot.
- [StaticMeshFitTool.en.md](./StaticMeshFitTool.en.md)
  Check selected Static Mesh assets against the Dungeon Generator grid and generate fitted copies. Epic/Fab version only.
- [UDungeonMeshSetDatabase.en.md](./UDungeonMeshSetDatabase.en.md)
  Manage visual themes such as floors, walls, roofs, and chandeliers.
- [FDungeonMeshParts.en.md](./FDungeonMeshParts.en.md)
  How to register a single mesh part.
- [FDungeonRandomActorParts.en.md](./FDungeonRandomActorParts.en.md)
  Probability-based actor parts.
- [FDungeonDoorActorParts.en.md](./FDungeonDoorActorParts.en.md)
  Actor parts for doors.
- [Environment.en.md](./Environment.en.md)
  Change sounds, room lights, post process, fog, reverb, and your own values by zone, room role, and depth, and let them fade along the corridors. Epic/Fab version only.

## Add Special Rooms and Events
- [ADungeonSubLevelScriptActor.en.md](./ADungeonSubLevelScriptActor.en.md)
  Parent class for hand-authored special-room sublevels. Epic/Fab version only.
- [UDungeonSubLevelDatabase.en.md](./UDungeonSubLevelDatabase.en.md)
  Register start rooms, goal rooms, and random special rooms. Epic/Fab version only.
- [ADungeonRoomSensorBase.en.md](./ADungeonRoomSensorBase.en.md)
  Base class for room-entry events, traps, and BGM switching.
  Choose which sensor class each room uses with `Gameplay.DungeonRoomSensorClass` in `UDungeonGenerateParameter`.
- [UDungeonInteriorDatabase.en.md](./UDungeonInteriorDatabase.en.md)
  Spawn furniture, decorations, and vegetation by tag. Epic/Fab version only.

## Advanced
- [LoadReduction.en.md](./LoadReduction.en.md)
  Keep large runtime dungeons comfortable by using `ADungeonMainLevelScriptActor` and `UDungeonComponentActivatorComponent` to reduce work for far-away actors, lights, AI, collision, and Tick.
- [GenerateMinimapTexture.en.md](./GenerateMinimapTexture.en.md)
  Generate minimaps from the dungeon and use them for saved textures or widget display. Epic/Fab version only.
- [ApplyMissionGraph.en.md](./ApplyMissionGraph.en.md)
  Build a progression route with locked doors and key placement using MissionGraph.
- [LayoutSnapshot.en.md](./LayoutSnapshot.en.md)
  Read the generated rooms, corridors, and gates from Blueprint or C++ to guide players along routes or export them to JSON.
- [CustomSelector.en.md](./CustomSelector.en.md)
  Replace mesh-set or part selection rules with built-in or Blueprint selector objects.
- [LobbyConnection.en.md](./LobbyConnection.en.md)
  Connect a prebuilt lobby or a hand-authored start-room sublevel to the dungeon. Epic/Fab version only.

## Debugging and inspection

- [Console command reference](./ConsoleCommands.en.md)
  Look up the environment debug display (Epic/Fab version), layout JSON export, and PVS validation commands.

## Minimum Required Assets
- `Generate parameter` asset
- Two `Mesh set database` assets
  One is usually for rooms and the other for aisles.
- A level for previewing the result
  You can either preview from `Window > DungeonGenerator` or place `ADungeonGenerateActor` in a level.

## Common Blockers
- The room or aisle `Mesh set database` is not assigned
- The `Mesh set database` contains no floor, wall, or roof mesh
- The sublevel `GridSize` does not match `Theme.HorizontalGridSize` / `Theme.VerticalGridSize` in `UDungeonGenerateParameter` (Epic/Fab version)
- You edited `UDungeonSubLevelDatabase` or `UDungeonInteriorDatabase` but forgot to run `Build` (Epic/Fab version)

## Read Next
- [QuickStart.en.md](./QuickStart.en.md)
  Start here if you want the fastest path to a working dungeon.
- [PrepareMeshParts.en.md](./PrepareMeshParts.en.md)
  Read this next if you want to start building your own floor, wall, roof, and slope meshes.
- [StaticMeshFitTool.en.md](./StaticMeshFitTool.en.md)
  Read this next if you want to check existing Static Mesh sizes or generate grid-fitted copies. Epic/Fab version only.
- [ADungeonGenerateActor.en.md](./ADungeonGenerateActor.en.md)
  Read this next if you want to generate dungeons in-game from a level.
- [LoadReduction.en.md](./LoadReduction.en.md)
  Read this next if your runtime dungeon contains many enemies, lights, decorations, or collision-heavy actors.
- [UDungeonGenerateParameter.en.md](./UDungeonGenerateParameter.en.md)
  Read this next if you want a full overview of the main generation settings.

