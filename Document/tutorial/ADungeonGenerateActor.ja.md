# ADungeonGenerateActor ガイド

`ADungeonGenerateActor` は、**レベル上に置いてダンジョン生成を実行する本番用アクター**です。  
エディタのプレビューだけなら `Window > DungeonGenerator` の方が速いですが、ゲーム中に生成したい場合や、レベルに固定で置きたい場合はこちらを使います。

## 役割
- `DungeonGenerateParameter` を読み込んでダンジョンを生成する
- 生成済みダンジョンを破棄する
- 必要に応じてミニマップやサブレベル連携を扱う（Epic/Fab 版）

## 最小セットアップ
1. レベルに `ADungeonGenerateActor` を配置します。
2. `DungeonGenerateParameter` に `Generate parameter` アセットを指定します。
3. 必要に応じて `AutoGenerateAtStart` を設定します。
4. プレイ開始時または Blueprint から `GenerateDungeon` を呼びます。

## 主なプロパティ
- `DungeonGenerateParameter`  
  必須です。生成ルール、見た目、サブレベル、センサー設定はほぼこのアセット経由で決まります。
- `AutoGenerateAtStart`  
  レベル開始時に自動生成するかどうかです。まずは `true` のまま確認すると分かりやすいです。
- `Dungeon Floor Slope Mesh Generation Method`  
  床 / スロープ / キャットウォークの生成方式です。大量配置ならインスタンス系が有利です。
- `DungeonWallRoofPillarMeshGenerationMethod`  
  壁 / 天井 / 柱の生成方式です。大量の壁や柱を使う場合は `Hierarchical Instanced Static Mesh` が有効です。
- `StartRoomSubLevelScriptActor`  
  すでにロード済みのロビー用サブレベルを、スタート部屋として扱いたいときに使います。Epic/Fab 版の機能です。

## 生成の呼び出し方
- `GenerateDungeon`  
  すでに割り当て済みの `DungeonGenerateParameter` を使って生成します。
- `GenerateDungeonWithParameter`  
  呼び出し時に別の `DungeonGenerateParameter` を渡して生成します。メモリ上だけで作成した一時Parameterも渡せます。
- `DestroyDungeon`  
  生成済みダンジョンを破棄します。

## 生成失敗を再現する
開発用Editorビルド（`JENKINS_FOR_DEVELOP=1`）のStandalone実行で`GenerateDungeonWithParameter`が失敗すると、渡したParameterが再現用Assetとして自動保存されます。`GenerateRandomParameter`でメモリ上だけに作成した一時Parameterにも対応しています。Releaseビルドでは失敗Assetを作成しません。

- `GenerateRandomParameter`へ保存済みの作成元Assetを渡していた場合は、同じフォルダへ`<作成元Asset名>_Failed_Seed_<Seed>`として保存されます。
- 一時Parameterに保存済みの作成元がない場合は、保存先を選ぶダイアログが表示されます。キャンセルすると取得したCopyは破棄されます。
- 保存Assetの`RandomSeed`には実際に失敗したSeedが固定されるため、そのAssetを割り当てて再生成すると同じ試行を再現できます。
- 失敗するたびに一意な名前の新しいAssetが作成されます。生成に成功した場合はAssetを作成しません。

失敗時の自動保存は開発用EditorビルドかつStandalone専用です。Multiplayer、Release版Editor、パッケージ版では通常どおり生成しますが、Assetは作成しません。問題を共有するときはSeedだけでなく、保存したParameter Assetと参照先のDatabaseやMeshも一緒に共有してください。

## ロビーと接続したい場合
ロビーとの接続にはサブレベルを使うため、Epic/Fab 版の機能です。  
ロード済みロビーをスタート部屋として使いたい場合は、`StartRoomSubLevelScriptActor` を利用します。  
このときは次の制約があります。

- `UDungeonGenerateParameter` 側で `Path.bMovePlayerStartToStartRoom = false` を設定します
- `UDungeonGenerateParameter` 側で `Path.StartRoomPolicy = UseCentralPoint` を設定します
- `UseMultiStart` は併用できません
- 候補に指定できるのは、現在ロード済みの `ADungeonSubLevelScriptActor` を持つサブレベルです
- このプリロード済みスタート部屋が設定されている間、`DungeonSubLevelDatabase.StartRoom` は開始部屋には使われません

ロビーを事前ロードせず、通常のサブレベル差し替えで固定スタート部屋を使いたい場合は [UDungeonSubLevelDatabase.ja.md](./UDungeonSubLevelDatabase.ja.md) を使ってください。  
使い分けは [LobbyConnection.ja.md](./LobbyConnection.ja.md) にまとめています。

## 運用のヒント
- まずはエディタの `Verify` で `DungeonGenerateParameter` を検証してから、このアクターに割り当てると手戻りが減ります。
- 見た目だけ確認したい段階では、プラグインウィンドウでのプレビューの方が速いです。
- ミニマップやサブレベル（Epic/Fab 版）などを追加するのは、基本生成が安定してからにするとデバッグしやすいです。

## 次に読む
- [UDungeonGenerateParameter.ja.md](./UDungeonGenerateParameter.ja.md)  
  このアクターが参照する設定アセット全体を確認できます。
- [LobbyConnection.ja.md](./LobbyConnection.ja.md)  
  既存ロビーや開始部屋サブレベルと接続したい場合の専用ガイドです。

## 関連ページ
- [QuickStart.ja.md](./QuickStart.ja.md)
- [UDungeonGenerateParameter.ja.md](./UDungeonGenerateParameter.ja.md)
- [LobbyConnection.ja.md](./LobbyConnection.ja.md)
- [UDungeonSubLevelDatabase.ja.md](./UDungeonSubLevelDatabase.ja.md)

