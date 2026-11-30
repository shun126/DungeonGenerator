# Dungeon Generator for Unreal Engine 5

[![license](https://img.shields.io/github/license/shun126/DungeonGenerator)](https://github.com/shun126/DungeonGenerator/blob/main/LICENSE)
[![Unreal Engine Supported Versions](https://img.shields.io/badge/Unreal_Engine-5.1~5.8-9455CE?logo=unrealengine)](https://www.unrealengine.com/)
[![release](https://img.shields.io/github/v/release/shun126/DungeonGenerator)](https://github.com/shun126/DungeonGenerator/releases)
[![downloads](https://img.shields.io/github/downloads/shun126/DungeonGenerator/total)](https://github.com/shun126/DungeonGenerator/releases)
[![stars](https://img.shields.io/github/stars/shun126/DungeonGenerator?style=social)](https://github.com/shun126/DungeonGenerator/stargazers)
[![Discord](https://img.shields.io/discord/768025826008498216)](https://discord.com/invite/Z5JWmk4X8J)
[![youtube](https://img.shields.io/youtube/views/1igd4pls5x8?style=social)](https://youtu.be/1igd4pls5x8)

**Design the adventure, not just the floor plan.**

Dungeon Generator creates replayable 3D dungeons for Unreal Engine 5 from your mesh parts and a designer-friendly set of parameters. Build branching routes, keys and locks, boss encounters, secrets, and rooms with distinct gameplay purposes, give every area its own atmosphere, then preview the result in the editor or generate it at runtime.

![Dungeon Generator preview](Document/Screenshot.gif)

Follow the [Quick Start](Document/tutorial/QuickStart.en.md) to generate your first dungeon, or view the production-focused [Epic/Fab version](https://fab.com/s/f5587c55bad0), which also includes ready-to-play sample maps.

## New in 2.1: Environments

A generated dungeon should not feel the same from the first room to the last. Version 2.1 adds **Environments**, which change the atmosphere as players explore. Sounds, room lights, post process, fog, reverb, and your own values follow the Zone, the room Role, and the depth from the start, and fade smoothly along the corridors between rooms.

- **Set it where you already design:** give the Theme a default, then override it per Zone or per room Role. A room Role takes priority over its Zone, so a boss room can feel different in every Zone.
- **Smooth transitions:** inside a room its environment is used as it is. In a corridor the two rooms at its ends are blended, half and half at the midpoint.
- **Sound that follows the space:** sounds set to *Mix* play from every room and crossfade as players move. Sounds set to *Separate*, such as music, are handed to your game through `OnSeparateSoundChanged`, which switches a little past the middle of a corridor so it does not flip back and forth.
- **Light, post process, fog, and reverb:** scale and tint each room's fill and guidance lights, blend post process per local player, and drive the level's Exponential Height Fog and reverb.
- **Deeper means darker, or brighter:** `Theme.EnvironmentDepth` pulls rooms toward another environment along a curve over their depth, so the atmosphere can build toward the goal within a single Zone.
- **Adjust instead of replacing:** `Environment Adjustment` lets a room Role scale lights and fog density and lay a post process over the room in every Zone.
- **Your own values:** subclass `UDungeonEnvironmentData` in Blueprint or C++. Numbers, colors, vectors, and rotators blend along corridors; everything else switches. React in `OnEnvironmentDataChanged` or `OnRoomChanged`.
- **Split-screen and multiplayer ready:** every machine works out the atmosphere for its own local players, so each player sees the atmosphere around their own camera.
- **Easy to check:** the `DungeonGenerator.Environment.Debug` console variable outlines every room in the color of where its environment comes from and prints each local player's environment on screen.

Environments are part of the [Epic/Fab version](https://fab.com/s/f5587c55bad0). See [Changing the Atmosphere with Environments](Document/tutorial/Environment.en.md) for a step-by-step guide.

### Also in 2.1

- **Shorter corridors:** the layout optimizer now accounts for floor height when it estimates a corridor, moves loops and shortcuts to the closest valid pair of rooms, and pulls rooms toward their neighbors. In vertical layouts without Keys And Locks, the total corridor length dropped by about a third, so players spend more time in rooms and less time walking.
- **Layout snapshot:** `UDungeonLayoutSnapshot` gives Blueprint and C++ read-only access to the generated rooms, connections, and gates, with queries such as `FindRoomAt`, `FindRoomPath`, and `FindConnectionAt`. The `DungeonGenerator.ExportLayoutJson` editor command writes it to JSON for your own tools ([guide](Document/tutorial/LayoutSnapshot.en.md)).

See the [CHANGELOG](CHANGELOG.md) for every change.

## Built on Dungeon Generator 2.0

Version 2.0 was a major redesign focused on three goals: **engaging level design, lived-in visual variety, and settings that are easier to tune**.

> **Warning — breaking changes:** Version 2 does not support migration from Version 1. Do not install v2 over a working v1 project or expect v1 Dungeon Generator assets and settings to be converted. Keep the v1 project and plugin version intact, and set up v2 separately as a new implementation.

- Choose a progression style instead of assembling every route rule by hand
- Give generated rooms clear purposes such as combat, treasure, rest, boss, and secret
- Change visuals and gameplay by depth, floor, Zone, or room Role
- Evaluate multiple layout candidates and keep the result that best matches your design intent
- Organize settings into `Theme`, `Structure`, `Path`, `Zones`, and `Gameplay`
- Connect generated room information to Blueprint or C++ gameplay systems
- Scale to larger runtime dungeons with detailed activation and load controls

For a complete feature comparison and guidance on rebuilding a v1 design in v2, see [v1.x and v2.0.0 Comparison](Document/tutorial/VersionComparison.en.md).

## Shape How the Dungeon Plays

Start with `Path.ProgressionPolicy` and choose the structure that fits your game:

| Progression Policy | Player experience | Good fit for |
| --- | --- | --- |
| `Free Exploration` | Loops, shortcuts, and optional side rooms | Roguelites, exploration, collection |
| `Start To Goal` | A readable main route with controlled branches | Dungeon crawlers and guided progression |
| `Keys And Locks` | Keys unlock a route that cannot be bypassed | Escape games and staged progression |
| `Boss Route` | Encounters and rest build toward a final boss | Action RPGs and boss-focused runs |
| `Hub Quest` | An early hub leads to several objective branches | Quest and objective-based layouts |

![Progression Policy styles](Document/tutorial/images/ProgressionPolicyStyles.png)

## Turn Rooms into Gameplay

Gameplay Roles describe why a room exists: `Combat`, `Treasure`, `Puzzle`, `Rest`, `Boss`, or `Secret`. Use those Roles from Room Sensors, Blueprint, or C++ to place enemies and rewards, trigger events, change decoration, or control pacing.

Roles provide design intent rather than forcing one game system. You decide what “Treasure” or “Boss” means in your project.

![Room Gameplay Role styles](Document/tutorial/images/RoomGameplayRoleStyles.png)

## Build a Dungeon That Feels Lived In

Dungeon Generator is built around reusable mesh parts and data assets, so one generation system can support many visual themes.

- Use your own floors, walls, roofs, slopes, pillars, doors, and Actors
- Vary Mesh Sets, Interiors, Fixtures, and vegetation by room Role or Zone
- Create hand-authored special rooms with sub-levels
- Combine procedural structure with authored furniture and decoration points
- Use selectors in Blueprint or C++ when random selection is not enough
- Change the atmosphere as players explore with [Environments](#new-in-21-environments)

Some of the advanced visual-production features above are exclusive to the Epic/Fab version, as described below.

## What You Can Build

- Editor previews and runtime-generated dungeons
- Single-floor and multi-floor 3D layouts
- Loops, branches, secret rooms, locked routes, and boss routes
- Room-driven combat, rewards, puzzles, rest areas, and events
- Areas with their own sound, light, and fog that build toward the goal (Epic/Fab version)
- Minimap and exploration-map experiences (Epic/Fab version)
- Multiplayer-oriented projects with dungeon replication support
- Custom generation and selection rules through Blueprint or C++
- Read the generated rooms, connections, and gates from Blueprint or C++, or export them to JSON for your own tools

Dungeon Generator is a strong fit for roguelikes, action RPGs, dungeon crawlers, exploration games, and prototypes that need replayable spaces without giving up control over pacing or identity.

## Epic/Fab Version

The [Epic/Fab version](https://fab.com/s/f5587c55bad0) is intended for production teams and creators who want the complete level-building workflow under the Epic license.

It adds:

- **New in 2.1:** Environments that change sounds, lights, post process, fog, reverb, and your own values by Zone, room Role, and depth ([guide](Document/tutorial/Environment.en.md))
- Sub-levels used as authored dungeon rooms
- Minimap generation and map-support features
- Interior and foliage decoration
- StaticMesh Fit Tool for adapting meshes to the dungeon grid
- Ready-to-play [sample maps](#sample-maps-epicfab-version) with meshes, Blueprints, and UI you can learn from

[![View Dungeon Generator on Fab](Document/Fab_Epic_Games.gif)](https://fab.com/s/f5587c55bad0)

If GPL is not suitable for your project, or you need the production-focused feature set, choose the [Epic/Fab version](https://fab.com/s/f5587c55bad0).

See the [product website](https://happy-game-dev.undo.jp/plugins/DungeonGenerator/index.html) for the full feature list.

## Open-Source Version

This repository provides the GPL-licensed open-source version. It is a good fit when you want to:

- Evaluate procedural dungeon generation in Unreal Engine 5
- Learn how a grid-based 3D dungeon generator is implemented
- Prototype gameplay before choosing a production workflow
- Study or customize the plugin source under the GPL

Plugin developers can explore the source to see how layout generation, voxel data, room metadata, runtime generation, and Unreal Engine integration work together.

The open-source version contains the plugin source code only. It does not include sample maps or sample assets, so you start from your own mesh parts as described in the Quick Start below.

## Quick Start

1. Install and enable the plugin in your Unreal Engine project.
2. From the `DungeonGenerator` category in the Content Browser, create one `Generate parameter` asset and two `Mesh set database` assets: one for rooms and one for aisles.
3. Add floor, wall, and roof meshes to both `Mesh set database` assets. Add slope meshes as well if the dungeon can have height differences.
4. In the `Generate parameter`, assign the room database to `Theme.DungeonRoomMeshPartsDatabase` and the aisle database to `Theme.DungeonAisleMeshPartsDatabase`.
5. Open `Window > DungeonGenerator`, select the `Generate parameter`, click `Verify` to find missing settings, then click `Generate dungeon` to preview the result.
6. To generate the dungeon in a level, place `ADungeonGenerateActor` and assign the same `Generate parameter` to it.

The [beginner-friendly Quick Start](Document/tutorial/QuickStart.en.md) explains each step. To use your own art, continue with [Preparing Mesh Parts](Document/tutorial/PrepareMeshParts.en.md).

## Sample Maps (Epic/Fab Version)

The Epic/Fab version includes ready-to-play sample maps in the plugin content, so no separate demo project is required. The open-source version does not include them, because they use features that are exclusive to the Epic/Fab version, such as the minimap, sub-levels, and interior decoration.

- `Content/Maps/Demonstration.umap` — standard dungeon generation, gameplay, minimap, and plugin-content example
- `Content/Maps/DemonstrationWithStartRoom.umap` — connects an authored start-room sub-level to the generated dungeon
- `Content/Maps/DemonstrationEnvironment.umap` — Ambience, music, fog, lights, post process, and reverb change as you explore. Airborne dust drifts more slowly as you approach a rest room. [Environment sample guide](Document/tutorial/Environment.en.md#try-the-sample-map)

If the `Content/Maps` folder is hidden, open the Content Browser settings and enable `Show Plugin Content`.

## Multiplayer

The server picks the seed and every peer builds the dungeon from it; only the seed and a checksum
are replicated. Two things follow from that.

**Use a saved Parameter Asset.** The parameter is replicated as an object reference, so it needs a
path that exists on every peer. A parameter created at runtime, including the result of
`GenerateRandomParameter`, has no such path, arrives at the client as null, and leaves that client
without a dungeon. The server reports `DG_NET_PARAMETER_NOT_REPLICABLE` when this happens.

**Build the server and the clients for the same platform.** Generation is only reproducible when
every peer runs the same plugin version, with the same Parameter Asset, built with the same
compiler. A Windows client with a Linux dedicated server is not verified for 2.0. When a client
does build a different dungeon, the checksum catches it, the dungeon is discarded and the
generation is failed rather than letting that player explore a world nobody else can see.

Handle both cases from `OnGenerationFailure`, then read the reason:

```cpp
for (const FDungeonValidationIssue& issue : DungeonGenerateActor->GetLastGenerationIssues())
{
    // DG_NET_CRC_MISMATCH or DG_NET_PARAMETER_NOT_REPLICABLE means this client cannot join
    // the dungeon the others are in. Leave the session instead of continuing.
    UE_LOG(LogTemp, Error, TEXT("%s: %s"), *issue.Code.ToString(), *issue.Message.ToString());
}
```

The plugin does not recover on its own, because it cannot. Retrying with another seed would
guarantee a different dungeon, retrying with the same seed repeats the same result, and asking the
server for a new one punishes every other player. Returning the player to a menu or reconnecting
is the game's decision. A client that fails once is not stuck for good: the next revision the
server publishes is applied normally.

Environments add no network traffic apart from the room lights. Every machine works out the
atmosphere for its own local players from the dungeon it built.

## Documentation

- [Tutorial index](Document/tutorial/README.en.md)
- [Quick Start](Document/tutorial/QuickStart.en.md)
- [Changing the Atmosphere with Environments](Document/tutorial/Environment.en.md)
- [Reading the Generated Layout](Document/tutorial/LayoutSnapshot.en.md)
- [v1.x and v2.0.0 Comparison](Document/tutorial/VersionComparison.en.md)
- [Preparing Mesh Parts](Document/tutorial/PrepareMeshParts.en.md)
- [Questions and support](https://github.com/shun126/DungeonGenerator/discussions)
- [Discord community](https://discord.com/invite/Z5JWmk4X8J)

## Requirements

- Unreal Engine 5.1 to 5.8
- Visual Studio 2022 when building the plugin from source

## License

The open-source version is distributed under the GNU General Public License v3.0 or later.

The Epic/Fab version is released under the Epic license. If GPL does not fit your project, use the [Epic/Fab version](https://fab.com/s/f5587c55bad0).
