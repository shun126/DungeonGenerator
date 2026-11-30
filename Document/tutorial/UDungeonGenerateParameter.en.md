# UDungeonGenerateParameter Guide

`UDungeonGenerateParameter` is the central settings asset for dungeon generation.
In v2.0, it is easiest to think about it as three groups: layout, Zone-based theme switching, and generated room information passed to user gameplay logic.

## Main data groups
In v2.0, many settings that used to be top-level v1 fields are grouped by purpose.

```mermaid
graph TD;
    Parameter["UDungeonGenerateParameter"] --> Theme["Theme<br/>visual assets and grid size"]
    Parameter --> Structure["Structure<br/>room count, room size, floor mode"]
    Parameter --> Path["Path<br/>start, goal, route model, loops, corridors"]
    Parameter --> Zones["Zones<br/>area-based visual switching"]
    Parameter --> Gameplay["Gameplay<br/>room roles, sensors, sublevels"]
    Theme --> MeshDb["Room and aisle Mesh Set Databases"]
    Theme --> InteriorDb["Interior Database<br/>Epic/Fab version"]
    Gameplay --> SensorDb["Gameplay Room Sensor"]
    Gameplay --> SubLevelDb["SubLevel Database<br/>Epic/Fab version"]
```

## Configure these first
- `Theme.DungeonRoomMeshPartsDatabase`
  Mesh Set Database for room floors, walls, ceilings, chandeliers, and similar visuals.
- `Theme.DungeonAisleMeshPartsDatabase`
  Mesh Set Database for aisle floors, walls, ceilings, and similar visuals.
- `Theme.HorizontalGridSize` / `Theme.VerticalGridSize`
  Base grid size used to align meshes, sublevels, and generated rooms.
- `RandomSeed`
  `0` means random every time. A fixed value is useful when checking the same result repeatedly.

## Layout settings
- `Structure.RoomCountRange`
  Inclusive room-count range. One value is selected when generation starts and shared by every layout candidate. Set Min and Max to the same value to use a fixed count without consuming random state.
- `Structure.RoomWidth` / `RoomDepth` / `RoomHeight`
  Generated room size. Larger values feel more like halls; smaller values feel more maze-like.
- `Structure.HorizontalRoomMargin` / `VerticalRoomMargin`
  Spacing between rooms.
- `Structure.FloorMode`
  `Free` allows rooms to spread horizontally and vertically, `Flat` keeps every room on one floor height, and `Vertical` favors upward and downward layouts.

## Path
`Path` contains start and goal selection, the progression model, loop routing, and corridor settings.

- `Path.StartRoomPolicy` / `Path.GoalRoomPolicy`
  How the start and goal rooms are selected.
- `Path.ProgressionPolicy`
  Chooses the progression model, such as a normal route, key-and-lock route, or boss route.

  | Policy | Use it when you want |
  | --- | --- |
  | `FreeExploration` | Open exploration with loops, shortcuts, and optional side rooms. |
  | `StartToGoal` | A readable main route from the start room to the goal room. |
  | `KeysAndLocks` | A validated key-and-lock route when the layout can place it; otherwise generation succeeds lock-free and reports `DG_GEN_KEYS_NOT_PLACED`. |
  | `BossRoute` | A route that builds toward a boss or final encounter near the goal. |
  | `HubQuest` | A hub-centered layout where the player can branch out to quest-like rooms. |

![Illustration of the five Progression Policies](images/ProgressionPolicyStyles.png)

In the image, `S` marks the start, `G` marks the goal, and the bright line shows a representative progression route. `Free Exploration` emphasizes loops and shortcuts, `Start To Goal` a readable main route, `Keys And Locks` the order of collecting a Key before passing a Lock, `Boss Route` a Boss near the end, and `Hub Quest` branches spreading from a central Hub. This is a conceptual illustration of the differences between Policies; it does not prescribe the exact room shapes or decoration that will be generated.

Keys And Locks placement is best effort. If the layout has no eligible room for the Unique Key, generation returns a reachable dungeon without keys or locks and reports `DG_GEN_KEYS_NOT_PLACED` through `GetLastGenerationIssues()`. See [ApplyMissionGraph.en.md](./ApplyMissionGraph.en.md) before making locks mandatory in your game.

```mermaid
graph LR;
    subgraph FreeExploration["Free Exploration"]
        FEStart["Start"] --> FERoomA["Room"]
        FERoomA --> FERoomB["Room"]
        FERoomB --> FEGoal["Goal"]
        FERoomA --> FEBranch["Side Room"]
        FEBranch --> FERoomB
        FERoomB --> FELoop["Loop Room"]
        FELoop --> FERoomA
    end
    subgraph StartToGoal["Start To Goal"]
        STGStart["Start"] --> STGConnector1["Connector"]
        STGConnector1 --> STGConnector2["Connector"]
        STGConnector2 --> STGGoal["Goal"]
        STGConnector1 --> STGBranch["Branch"]
    end
    subgraph KeysAndLocks["Keys And Locks"]
        KLStart["Start"] --> KLKey1["Key"]
        KLKey1 --> KLLock1["Locked Door"]
        KLLock1 --> KLKey2["Unique Key"]
        KLKey2 --> KLLock2["Goal Lock"]
        KLLock2 --> KLGoal["Goal"]
    end
    subgraph BossRoute["Boss Route"]
        BRStart["Start"] --> BRBuild1["Combat"]
        BRBuild1 --> BRRest["Rest"]
        BRRest --> BRBoss["Boss"]
        BRBoss --> BRGoal["Goal"]
    end
    subgraph HubQuest["Hub Quest"]
        HQStart["Start"] --> HQHub["Hub"]
        HQHub --> HQCombat["Combat Branch"]
        HQHub --> HQTreasure["Treasure Branch"]
        HQHub --> HQPuzzle["Puzzle Branch"]
        HQHub --> HQGoal["Goal"]
    end
```

  Choose `Path.ProgressionPolicy` first. It is the main control for the route archetype, while `Path.MainRouteBias`, `Path.LoopRouteDensity`, and `Path.ExtraCorridorComplexity` are advanced fine-tuning controls inside the selected style.
  Version 1 assets are not migrated automatically. When rebuilding settings manually, the old `UseMissionGraph = true` concept corresponds to `KeysAndLocks`; a normal start-to-goal route corresponds to `StartToGoal`.
- `Path.LayoutCandidateCount`
  Controls how many layout candidates are generated and compared before the best candidate is selected.
  Higher values make it easier to choose a better layout, but they also increase generation cost. Start with `3`, use `4-8` for a balance of quality and cost, and use `9-16` mainly for editor previews or fixed-seed tuning.
  Internally, `1` and `2` are still treated as at least `3` candidates. Values above `8` can become expensive for runtime generation.
- `Path.MainRouteBias`
  Advanced tuning for main-route emphasis. `0` uses the selected progression style baseline. Negative values nudge the layout toward more branch rooms. Positive values nudge it toward a longer main route with fewer branch rooms.
- `Path.LoopRouteDensity`
  Advanced tuning for loop routing and alternate routes. `0` uses the selected progression style baseline. Higher values add more loops where the policy allows them. `KeysAndLocks` progression disables unsafe loops so the player cannot bypass locked doors. In `StartToGoal`, `BossRoute`, and `HubQuest`, loops can connect intermediate rooms, but the goal room remains a single endpoint. `FreeExploration` can also connect loops near the goal.
- `Path.ExtraCorridorComplexity`
  Advanced tuning that permits additional intersections and corridor complexity. `0` keeps the simplest baseline. In `KeysAndLocks`, the value still applies to unlocked aisles; locked aisles always disable intersections and merging so no bypass can appear around the lock. In the current Details panel the field becomes read-only after selecting `KeysAndLocks`; set the value before changing the Policy, or set it from Blueprint/C++ when you intentionally want complexity on unlocked aisles.
- `Path.CorridorCeilingHeightPolicy`
  Selects aisle ceiling height from `1 Grid`, `2 Grids`, and `Random`. This affects both the look and the vertical space available for aisle-side decoration.

## Gameplay.RoomRoles
`Gameplay.RoomRoles.Roles` controls which gameplay role is more likely to be assigned to generated branch rooms, and can also override room visuals, interiors (Epic/Fab version), and fixtures for each gameplay role.
Available branch gameplay roles are `None`, `Combat`, `Treasure`, `Puzzle`, `Rest`, and `Secret`.

| Role | Typical use |
| --- | --- |
| `None` | A normal room with no special gameplay meaning. |
| `Combat` | Enemy encounters or combat-focused room events. |
| `Treasure` | Rewards, loot, keys, or other pickups. Key and unique-key rooms in `KeysAndLocks` progression are treated as `Treasure`. |
| `Puzzle` | Switches, mechanisms, riddles, or interaction challenges. |
| `Rest` | Safe or lower-pressure rooms between stronger encounters. |
| `Boss` | A major encounter, usually assigned by `BossRoute` near the end of the main path. |
| `Secret` | Hidden discoveries, optional rewards, or secret events. |

![Room concepts for each Gameplay Role](images/RoomGameplayRoleStyles.png)

The image illustrates how each Role can be used in a game. `None` is a normal room without a special purpose, `Combat` an encounter, `Treasure` a reward or key, `Puzzle` a mechanism or challenge, `Rest` a break, `Boss` a major encounter, and `Secret` hidden content. Assigning a Role does not automatically place the pictured enemies, treasure chests, or puzzles. Use the generated Role in Room Sensor Blueprint logic and Role-specific Theme Overrides to build the actual gameplay and visuals.

`Start`, `Goal`, `Hub`, `Connector`, `Branch`, and `DeadEnd` are structural roles controlled by route logic. `BossRoute` assigns the `Boss` gameplay role near the end of the main path. `HubQuest` marks an early main-path room as a structural `Hub`. A `Boss` profile can provide role-specific room meshes, interiors, fixtures, and a Room Sensor override.

To create more secret rooms, increase `BranchSelectionWeight` on the `Secret` profile. There is no separate setting just for secret-room probability.

- `Gameplay.RoomRoles.Roles[].ThemeOverride.Environment`
  Environment used by rooms with this role: sounds, room lights, post process, fog, reverb, and custom data. Turn on `bOverrideEnvironment` to replace the Zone or Theme environment **entirely**. Epic/Fab version only.
- `Gameplay.RoomRoles.Roles[].EnvironmentAdjustment`
  Adjusts the environment that rooms with this role use without replacing it. It scales the base fill light, the guidance light, and the fog density, and lays a post process over the room. For example, setting `Base Fill Light Intensity Scale` to `0.5` on `Boss` makes every boss room darker in every Zone. The default changes nothing. Epic/Fab version only.

```mermaid
graph TD;
    Profiles["Gameplay.RoomRoles.Roles"] --> Weights["BranchSelectionWeight<br/>None, Combat, Treasure, Puzzle, Rest, Secret"]
    Weights --> BranchRooms["Generated branch rooms"]
    BossPolicy["Path.ProgressionPolicy = BossRoute"] --> BossRoom["Boss gameplay role<br/>near the end of the main path"]
    KeyPolicy["Path.ProgressionPolicy = KeysAndLocks<br/>when placement succeeds"] --> KeyRooms["Key and UniqueKey rooms<br/>Treasure gameplay role"]
    BranchRooms --> GeneratedInfo["Generated room information<br/>RoomGameplayRole"]
    BossRoom --> GeneratedInfo
    KeyRooms --> GeneratedInfo
    GeneratedInfo --> Sensor["ADungeonRoomSensorBase<br/>Blueprint branching"]
    GeneratedInfo --> RoleTheme["Gameplay.RoomRoles<br/>Room Mesh Set, Interior, Fixture override"]
```

Role theme priority for room visuals is `Gameplay.RoomRoles` -> `Zones` -> `Theme`. Role overrides apply to generated rooms. Aisle meshes, aisle interiors, and slope interiors use `Zones` -> `Theme`.

```mermaid
graph TD;
    Room["Generated room"] --> RoleCheck{"Role override exists?"}
    RoleCheck -->|"Yes"| RoleDb["Gameplay.RoomRoles<br/>Room Mesh Set, Interior, Fixture override"]
    RoleCheck -->|"No"| ZoneCheck{"Matching Zone override exists?"}
    ZoneCheck -->|"Yes"| ZoneRoomDb["Zones.ThemeOverride<br/>Room Mesh Set Database"]
    ZoneCheck -->|"No"| ThemeRoomDb["Theme.DungeonRoomMeshPartsDatabase"]
    Aisle["Generated aisle"] --> AisleZoneCheck{"Matching Zone override exists?"}
    AisleZoneCheck -->|"Yes"| ZoneAisleDb["Zones.ThemeOverride<br/>Aisle Mesh Set Database"]
    AisleZoneCheck -->|"No"| ThemeAisleDb["Theme.DungeonAisleMeshPartsDatabase"]
```

## Zones
`Zones` switches Theme data by progress and floor range.

- `Zones[].Name`
  Zone name. This is also passed to generated room information.
- `Zones[].ProgressRange`
  Progress range from the start room.
- `Zones[].FloorRange`
  Floor range where the Zone applies.
- `Zones[].SelectionWeight`
  Relative weight used when more than one Zone matches the same progress and floor. A value of `0` prevents that Zone from being selected.
- `Zones[].ThemeOverride`
  Optional room and aisle Mesh Set Databases, Interior Database (Epic/Fab version), Fixtures, and aisle-slope base-light settings used only in that Zone. Enable `bOverrideAisleSlopeBaseLight` to replace the complete inherited light setting.
- `Zones[].ThemeOverride.Environment`
  Environment used by rooms in that Zone. Turn on `bOverrideEnvironment` to replace the Theme environment entirely. Rooms whose role sets its own environment use the role's environment instead. Epic/Fab version only.
- `Zones[].GameplayOverride`
  Optional Room Sensor class and aisle actor overrides used only in that Zone.

If multiple Zones overlap, only Zones whose `ProgressRange` and `FloorRange` both match are included in the random draw. Non-overlapping Zones behave like direct range switches.

Theme priority is simple: a matching room role override is used first for room meshes, interiors, and fixtures, then the matching Zone override, then the standard settings in `Theme`. Aisles and slopes use the Zone override or the standard settings in `Theme`.

## Gameplay
`Gameplay` connects generated layout information to Room Sensors, role overrides, aisle actors, and special-room sublevels.

- `Gameplay.DungeonRoomSensorClass`
  Default `ADungeonRoomSensorBase`-derived Blueprint used in generated rooms. `Gameplay.RoomRoles.Roles[].GameplayOverride` has first priority, then `Zones[].GameplayOverride`, then this default.
- `Gameplay.SpawnActorInAisle`
  Default actor Blueprint candidates spawned inside generated aisles. `Zones[].GameplayOverride.SpawnActorInAisle` replaces this list for matching aisle Zones.
- `Gameplay.DungeonSubLevelDatabase`
  Registers sublevels for start rooms, goal rooms, and special rooms. Epic/Fab version only.

Enemies, rewards, traps, and other gameplay content are not placed directly by a reward category in this parameter. Implement them in `ADungeonRoomSensorBase` using generated room information such as `bSecretRoom`, `bDeadEndRoom`, `bMainPathRoom`, `bLockedRouteRoom`, `ZoneName`, and `DepthFromStartRatio`.

For quick tests, assign a Room Sensor Blueprint through `Gameplay.DungeonRoomSensorClass` and start with the `ADungeonRoomSensorBase` `DungeonGenerator|Helper` parameters before adding detailed Blueprint branching.

```mermaid
graph TD;
    GeneratedRoom["Generated room information<br/>role, zone, depth, route flags"] --> SensorClass["Gameplay.DungeonRoomSensorClass<br/>Role and Zone overrides"]
    SensorClass --> Sensor["ADungeonRoomSensorBase-derived Blueprint"]
    Sensor --> GameplayContent["Enemies, rewards, traps, BGM, room events"]
    GeneratedRoom --> SubLevelDb["Gameplay.DungeonSubLevelDatabase"]
    SubLevelDb --> SpecialRoom["Start, goal, preferred, or random special-room sublevel"]
```

## Theme
- `Theme.DungeonInteriorDatabase`
  Database that places furniture, decoration, vegetation, and other props by tag. Epic/Fab version only.
- `Theme.Fixtures`
  Candidates and selection rules for pillars, torches, doors, and Unique Lock doors. `UniqueDoorParts` is mainly used for goal or boss doors created by Keys And Locks progression, and falls back to `DoorParts` when left empty.
- `Theme.Fixtures.*PartsSelector`
  Selector objects used when choosing fixture candidates such as pillars, torches, doors, and Unique Lock doors.
- `Theme.Environment`
  Default environment for rooms that no role or Zone overrides. It groups sounds, room lights, post process, fog, reverb, and custom data. Inside a room, that room's environment is used as it is; in a corridor, the environments of the rooms at both ends are blended smoothly. Epic/Fab version only.
- `Theme.EnvironmentDepth`
  Environment that the dungeon approaches as the player goes deeper, independent of Zones. The `Weight By Depth` curve sets how strongly it applies at each depth from the start, for example to thicken the fog toward the goal. It affects post process, fog, lights, and custom data, but not sounds or reverb. Epic/Fab version only.
- `Theme.AisleSlopeBaseLight`
  Configures the shadow-free Point Light that keeps aisle slopes outside rooms readable. One server-generated, replicated light actor is placed above the midpoint of each slope, so resolved Zone overrides also appear for existing and late-joining clients. You can adjust whether it is enabled, its intensity units and value, color, attenuation radius, and height above the slope surface. Room slopes are excluded and continue to use Room Sensor guidance lights.

Each aisle-slope light uses a dedicated actor registered with the dungeon partition at that slope. Its light is hidden automatically at long range. Because it does not cast shadows, an excessive `Attenuation Radius` can leak through walls or between floors. Start with the default and increase it gradually.

A room uses the first environment that is set, in the order room role -> Zone -> Theme. For when to use each place, how sounds are played, and how to react from Blueprint, see [Environment.en.md](./Environment.en.md).

Vegetation (Epic/Fab version) and Actor distribution settings now belong to the Dungeon Generator Actor's `GenerationPerformance`, not the Theme. This lets the same Parameter Asset use different frame budgets for each map or runtime environment. See [LoadReduction.en.md](./LoadReduction.en.md) for details.

## Recommended workflow
First stabilize generation with `Structure`, `Path`, and `Theme`.
Then use `Gameplay.RoomRoles` to tune branch-room roles and role-specific room visuals, interiors, fixtures, or sensors, `Zones` to switch visuals and aisle actors by area, and `Gameplay.DungeonRoomSensorClass` plus `ADungeonRoomSensorBase` to implement enemies, rewards, traps, and room-specific events.
Once the layout works, tune sounds, brightness, and fog by area with the environments in `Theme.Environment`, `Zones`, and `Gameplay.RoomRoles`, so the same meshes feel different in each part of the dungeon.

## Related Pages
- [Environment.en.md](./Environment.en.md)
- [UDungeonMeshSetDatabase.en.md](./UDungeonMeshSetDatabase.en.md)
- [UDungeonSubLevelDatabase.en.md](./UDungeonSubLevelDatabase.en.md)
- [ADungeonRoomSensorBase.en.md](./ADungeonRoomSensorBase.en.md)
