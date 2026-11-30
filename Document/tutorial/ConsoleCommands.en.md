# Console command reference

| Example | What it does | Where to use it |
| --- | --- | --- |
| `DungeonGenerator.Environment.Debug 1` | Colors room outlines by where their environment settings come from and shows corridor progress and blended custom values. Use `0` to hide the display. [Environment debug display](./Environment.en.md#checking-the-result) | During play in the Epic/Fab version, except in Shipping builds |
| `DungeonGenerator.ExportLayoutJson` | Exports generated rooms, corridors, and gates to JSON under `Saved/DungeonGenerator/Layout` by default. Add an output directory after the command to change the location. [Exporting to JSON](./LayoutSnapshot.en.md#exporting-to-json) | Editor |
| `DungeonGenerator.PVS.ValidateOptimization 1` | Compares optimized visibility tests with the reference implementation during PVS calculation. Use `0` to disable the comparison. | Editor |
