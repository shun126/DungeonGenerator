# Changing the Atmosphere with Environments

This page explains how to change the atmosphere of a dungeon as the player moves through it: sounds, room lights, post process, fog, reverb, and your own values.  
Environments are a feature of the Epic/Fab version.

## Goal
- Give each zone and each kind of room its own atmosphere
- Let the atmosphere fade smoothly along the corridors between rooms
- Make the dungeon feel deeper as the player approaches the goal

## How it works
An **environment** is a set of atmosphere settings. Every room uses one environment.

- Inside a room, the room's environment is used as it is.
- In a corridor, the environments of the two rooms at its ends are blended. Halfway along the corridor, the two are mixed half and half.

Which environment a room uses is decided in this order. The first one that is set wins.

1. The room's **Role** (Combat, Treasure, Boss, and so on)
2. The room's **Zone**
3. The **Theme** default

Nothing is sent over the network except the room lights. Every player's machine works out the atmosphere for its own players, so each player in a split-screen or online game sees the atmosphere around their own camera.

## Try the sample map
Before setting up your own, play the sample to see and hear what environments do.

1. Turn on **Show Plugin Content** in the Content Browser settings.
2. Open `Plugins > DungeonGenerator Content > Maps > DemonstrationEnvironment`.
3. Press **Play** and walk from the start toward the goal.

| Where | What changes |
| --- | --- |
| Entrance (the Theme default) | Wind, warm dusty fog, and the echo of a hall |
| Waterway (a Zone) | Dripping water, blue-green mist, cooler colors, and the echo of a cave |
| Depths (a Zone) | A low drone, red haze, darker lights, and faded colors |
| Rest rooms (a room Role) | Calm music, brighter lights, and thin fog |
| Boss room (a room Role) | Boss music, dense red fog, dark lights, and darkened screen edges |
| Treasure rooms (a room Role) | Brighter lights through `Environment Adjustment`, keeping the Zone's atmosphere |
| Toward the goal | The fog thickens and the colors fade further through `Environment Depth` |

The environments at either end blend as you walk through a corridor. Walk to a Rest room and back to see how the dust moves. Its sideways drift slows as you approach the room. Inside, the dust settles slowly. The drift picks up on the way back.

The sample uses these assets. Copy them when you start your own setup:

- `Environment/DGP_SampleEnvironment`: the parameter asset with the environments above
- `Environment/Actors/BP_SampleDungeonMusicPlayer`: plays the `Separate` music (see [Playing music with the sample music player](#playing-music-with-the-sample-music-player))
- The level's **Exponential Height Fog**, with **Volumetric Fog** turned on so the fog glows around the room lights

## Where to set it
Open your `DungeonGenerateParameter` asset.

| What you want | Where to set it |
| --- | --- |
| The default for the whole dungeon | `Theme > Environment` |
| A different atmosphere for one zone | `Zones > (the zone) > Theme Override`: turn on `Override Environment` and edit `Environment` |
| A different atmosphere for one kind of room | `Gameplay > Room Roles > (the role) > Theme Override`: turn on `Override Environment` and edit `Environment` |
| A small change on top of the zone, such as darker boss rooms | `Gameplay > Room Roles > (the role) > Environment Adjustment` |
| A change that grows toward the goal | `Theme > Environment Depth` |

> Turning on `Override Environment` replaces the **whole** environment. Settings you leave empty there are not taken from the theme. If you only want to shift a zone's atmosphere for one kind of room, use `Environment Adjustment` instead.

## What an environment contains

### Sounds
Add sounds to `Sounds`. Each sound has a **Channel** name and a **Mode**.

- **Channel**: any name you like, such as `Ambience` or `Music`. Sounds with the same channel name in different environments are treated as a pair.
- **Mode**:
  - `Mix`: the plugin plays the sound in every room that uses it. As the player walks between rooms, the sounds of the two rooms overlap and fade into each other. Good for ambience such as wind or dripping water.
  - `Separate`: the plugin does **not** play the sound. It only tells your game which sound should be playing now, so you can switch it however you like. Good for music that should change at a clear point.

Tips for `Mix` sounds:
- Use a looping sound.
- For music, turn off `Spatialize` so that the sound is not panned left and right.
- To keep layered music in sync, set the sound asset's `Virtualization Mode` to `Play When Silent`.
- If you can hear the next room through the wall, make `Falloff Grids` smaller.

### Room lights
`Lights` scales and tints the base fill light and the guidance light of each room.  
The values are decided once per room by the server when the dungeon is generated, and every player receives the same lights.

### Post process
`PostProcess` works like a Post Process Volume. Only the properties whose check box is turned on take effect.

> A property fades smoothly between two rooms only when **both** environments turn it on. If only one environment turns it on, it switches at the room boundary instead. Turn the same properties on in every environment that should fade them.

### Fog
`Fog` changes the **Exponential Height Fog** already placed in your level. If the level has no Exponential Height Fog, nothing happens.  
Values whose check box is off keep the level fog's own values.  
The fog is shared by everyone on one machine, so in split screen it follows the first player.

### Reverb
`Reverb` takes a Reverb Effect asset. Leave it empty for no reverb.  
Like the fog, the reverb is shared by everyone on one machine.  
In a corridor the reverb switches a little past the middle, so standing in the middle does not make it flicker.

### Custom data
`Custom Data` holds your own values. See [Adding your own values](#adding-your-own-values) below.

## Adjusting a kind of room: Environment Adjustment
`Environment Adjustment` on a room role shifts whichever environment the room uses, instead of replacing it.  
For example, set `Base Fill Light Intensity Scale` to `0.5` on the `Boss` role to make every boss room darker, in every zone.

| Setting | Effect |
| --- | --- |
| `Base Fill Light Intensity Scale` | Multiplies the room's base fill light |
| `Guidance Light Intensity Scale` | Multiplies the room's guidance light |
| `Fog Density Scale` | Multiplies the fog density in the room |
| `Post Process` | Laid over the room's post process. Properties turned on here replace the environment's values |

The default values change nothing.

## Getting deeper: Environment Depth
`Theme > Environment Depth` is an environment that the dungeon gradually approaches as the player goes deeper, regardless of zones.

1. Open `Weight By Depth` and add keys to the curve.
   - The horizontal axis is how deep the room is: `0` is the start room and `1` is the deepest room.
   - The vertical axis is how strongly the depth environment is applied: `0` is not at all and `1` is fully.
   - For example, keys at (0, 0) and (1, 1) make the effect grow steadily toward the goal.
2. Set the `Post Process`, `Fog`, `Lights`, and `Custom Data` you want at full depth.

Leave the curve empty to turn the depth environment off.  
Sounds and reverb are not affected, because there is nothing in between two sounds.

## Reacting from Blueprint
Get `Dungeon Environment Subsystem` with the **Get Dungeon Environment Subsystem** node. It exists only while the game is running.

| Event or function | When to use it |
| --- | --- |
| `On Separate Sound Changed` | Called when the sound a `Separate` channel should play changes. `Sound` is empty when the channel should become silent. Play, stop, or crossfade the sound here |
| `Get Separate Sound` | Ask which sound a channel should play right now, for example when your music system starts after the player has already entered the dungeon |
| `On Room Changed` | Called when a local player enters another room. Walking through a corridor does not change the room |
| `Get Current Room` | Ask which room a local player was last in |
| `Get Environment Data` | Read your own blended values. See below |

> `On Room Changed` follows the camera and happens on each machine separately. For gameplay that the server decides, such as spawning enemies, use the [Room Sensor](./ADungeonRoomSensorBase.en.md) instead.

### Playing music with the sample music player
The plugin does not play `Separate` sounds. If you only need music that crossfades when the environment changes, place `BP_SampleDungeonMusicPlayer` in your level instead of writing the Blueprint yourself.

- It plays the `Separate` sound of one channel and crossfades to the next one. When the channel becomes silent, the music fades out.
- In split screen, one piece of music is shared, so it follows the first local player.
- It does nothing on a dedicated server, and nothing is sent over the network.

| Setting | Meaning |
| --- | --- |
| `Channel` | The channel to play. It must match the `Channel` of the `Separate` sounds in your environments. The default is `Music` |
| `Fade In Seconds` / `Fade Out Seconds` | How long the new music fades in and the previous music fades out |
| `Volume Multiplier` | Scales the volume of every track. The music player placed in the sample map uses `0.6` |

To play the music another way, such as with a stinger before the boss music, create a Blueprint whose parent class is `Dungeon Sample Music Player` and override **Change Music**. Call the parent function if you want to keep the crossfade.

## Adding your own values
You can add your own values to an environment, such as wind strength, a color for your materials, or a weather name. The plugin blends them for you.

1. Create a Blueprint Class whose parent class is `Dungeon Environment Data`.
2. Add variables and turn on **Instance Editable** (the eye icon) for each one. Only instance-editable variables are blended.
3. Override **On Environment Data Changed** and apply the values to your game there, for example with `Set Scalar Parameter Value` on a Material Parameter Collection.
4. In your parameter asset, add the class to `Custom Data` in each environment and set the values.

How values are blended:
- Float, Vector, Vector 2D, Rotator, and Linear Color fade smoothly along the corridor.
- Everything else (Boolean, Integer, Name, assets, and so on) switches a little past the middle of the corridor.
- If an environment does not have your class, the class's default values are used there.

To change how one variable is blended, override **Get Property Blend Mode** and return `Lerp` or `Switch` for that variable's name.  
To blend in a completely different way, override **Blend Environment Data**. Call the parent function to keep the default behavior for the other variables.

Variables that are not Instance Editable are left alone, so you can use them to keep state, such as a reference to a component you created.

### Moving dust with the sample custom data

Open `Environment/BP_AirflowEnvironmentData` to see the `Wind Strength` float inherited from `Dungeon Sample Airflow Data`. In `DGP_SampleEnvironment`, the `Custom Data` sets this value to `1` in ordinary environments and `0` in Rest rooms. The level's **Dungeon Sample Airborne Dust** actor reads the first local player's blended value through `Get Environment Data` and uses it to set the sideways speed of the dust.

## Checking the result
Open the console during play and enter:

```
DungeonGenerator.Environment.Debug 1
```

- Every room is outlined in the color of where its environment comes from (Theme, Zone, or Role), with its depth weight.
- The top of the screen shows each local player's environment, corridor progress, room, `Separate` sounds, custom data, fog, and reverb.

Enter `DungeonGenerator.Environment.Debug 0` to hide it. The display is unavailable in Shipping builds. See the [console command reference](./ConsoleCommands.en.md) for other commands.

## Notes
- Post process, fog, reverb, sounds, and the Blueprint events work only while the game is running, not in the editor viewport.
- Fog and reverb are shared by everyone on one machine. Post process and `Separate` sounds are per player.
- While the player is somewhere that is neither a room nor a corridor, the last room and sounds are kept.
- When the dungeon is destroyed, the fog returns to the level's own values, the reverb stops, `Separate` channels become silent, and custom data returns to its default values.
