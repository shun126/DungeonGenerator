# コンソールコマンド一覧

| 入力例 | 用途 | 使える場所 |
| --- | --- | --- |
| `DungeonGenerator.Environment.Debug 1` | 部屋を環境設定の出どころごとに色分けし、通路の進み具合や独自データの合成値を表示します。`0` で表示を消します。 [環境のデバッグ表示](./Environment.ja.md#結果を確かめる) | Epic/Fab 版のプレイ中。Shipping ビルドを除きます |
| `DungeonGenerator.ExportLayoutJson` | 生成済みの部屋、通路、門を JSON に書き出します。既定の出力先は `Saved/DungeonGenerator/Layout` です。コマンドの後ろに出力先を指定できます。 [JSON に書き出す](./LayoutSnapshot.ja.md#json-に書き出す) | エディタ |
| `DungeonGenerator.PVS.ValidateOptimization 1` | PVS の計算中に、最適化した可視判定を参照実装と照合します。開発者が判定の一致を確認するための設定です。`0` で照合をオフにします。 | エディタ |
