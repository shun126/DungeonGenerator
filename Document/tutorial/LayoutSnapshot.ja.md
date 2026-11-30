# 生成したレイアウトを読み取る

このページでは、生成したダンジョンの部屋、通路、門を Blueprint や C++ から読み取る方法を説明します。  
読み取りには **レイアウトのスナップショット**（`UDungeonLayoutSnapshot`）を使います。オープンソース版と Epic/Fab 版の両方で使えます。

## 目標
- プレイヤーが今どの部屋にいるか、どの通路のどのあたりにいるかを調べる
- スタートからゴールまでの道順を調べ、ヒントやナビゲーションに使う
- Boss の部屋や Treasure の部屋など、役割ごとに部屋を探す
- 生成結果を JSON に書き出し、自分のツールで確かめる

## しくみ
スナップショットは、生成したダンジョンを読み取り専用でまとめたデータです。次の3つを持っています。

| データ | 中身 |
| --- | --- |
| 部屋（`FDungeonLayoutRoom`） | Room Sensor が受け取るものと同じ部屋情報（`Info`）、グリッド上の範囲、階、つながっている接続 |
| 接続（`FDungeonLayoutConnection`） | 2つの部屋（`RoomA`、`RoomB`）をつなぐ通路。主経路か、鍵がかかっているか、階段や坂があるか、どの Zone か |
| 門（`FDungeonLayoutGate`） | 部屋と通路がつながる開口部。位置、向き、鍵 |

部屋は `Info.Identifier` の番号で指定します。問い合わせの関数はどれも、この番号を受け取ったり返したりします。

- スナップショットは、各プレイヤーのマシンが同じ乱数の種から同じものを作ります。そのため、ネットワークでは送られません。
- 座標はグリッドで持っていて、問い合わせの時にワールド座標へ変換します。生成後にダンジョンを動かしても、正しい位置が返ります。

## 取得する
1. Dungeon Generate Actor の **On Generation Success** イベントを使います。
2. そこで **Get Layout Snapshot** を呼び出し、結果を変数に保存します。
3. Dungeon Generate Actor の **On Layout Invalidated** イベントで、保存した変数を空にします。

スナップショットを使えるのは、`On Generation Success` から `On Layout Invalidated` までの間です。ダンジョンを破棄したり作り直したりすると `On Layout Invalidated` が呼ばれ、古いスナップショットは使えなくなります。使えるかどうかは **Is Valid Snapshot** で確かめられます。

## 調べられること

### ダンジョン全体
| 関数 | 返すもの |
| --- | --- |
| `Get Rooms` / `Get Connections` / `Get Gates` | すべての部屋、接続、門 |
| `Get Start Room Identifier` / `Get Goal Room Identifier` | スタートとゴールの部屋の番号 |
| `Get Seed` | ダンジョンを生成した乱数の種。作り直しで成功した場合は、成功した時の種です |

### 場所から調べる
| 関数 | 使う場面 |
| --- | --- |
| `Find Room At` | ワールド座標がどの部屋の中かを調べます。通路やダンジョンの外なら `false` です |
| `Find Connection At` | ワールド座標がどの通路の上かを調べます。`Out Progress` は `GateA` で `0`、`GateB` で `1` です |

門は部屋の中にあるため、部屋を優先したい場合は先に `Find Room At` を調べてから `Find Connection At` を使ってください。

### 部屋を探す・道順を調べる
| 関数 | 使う場面 |
| --- | --- |
| `Find Room` | 番号から部屋の情報を取り出します |
| `Get Rooms By Gameplay Role` | Boss、Treasure などの役割を持つ部屋を探します |
| `Get Rooms By Zone` | ある Zone の部屋を探します。`-1`（INDEX_NONE）を渡すと、どの Zone にも入らなかった部屋が返ります |
| `Get Connected Rooms` | ある部屋と直接つながっている部屋を探します |
| `Find Room Path` | 2つの部屋の間で、通る接続が一番少ない道順を調べます。結果は出発の部屋から始まり、到着の部屋で終わります |
| `Get Connection Cells` | 通路が通るセルの床の中心を、`GateA` から `GateB` の順に返します。通路に沿って何かを並べる時に使います |
| `Grid To World` | グリッド座標を、そのセルの床の中心のワールド座標に変換します |

`Get Connected Rooms` と `Find Room Path` の `Respect Locks` をオンにすると、鍵のかかった接続を通れないものとして扱います。鍵を持っていないプレイヤーに、今行ける場所だけを案内したい場合に使います。

## 例: ゴールへの道順を表示する
1. `On Generation Success` で `Get Layout Snapshot` を呼び、変数に保存します。
2. プレイヤーの位置で `Find Room At` を呼び、今いる部屋の番号を得ます。
3. `Find Room Path` に、今いる部屋の番号と `Get Goal Room Identifier` を渡します。
4. 返ってきた部屋の番号を順に `Find Room` で調べ、ミニマップに印を付けたり、矢印を出したりします。

C++ では次のように書けます。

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

## JSON に書き出す
エディタでダンジョンを生成した状態で、コンソールに次を入力します。

```
DungeonGenerator.ExportLayoutJson
```

- ワールドにある生成済みのダンジョンごとに、`Saved/DungeonGenerator/Layout/Layout_<アクター名>_<乱数の種>.json` が書き出されます。
- 書き出し先を変えたい場合は、`DungeonGenerator.ExportLayoutJson "D:/Output"` のように、ディレクトリを後ろに付けます。
- 通路のセルは書き出されません。必要な場合は `Get Connection Cells` で取得してください。
- エディタ専用のコマンドです。パッケージしたゲームでは使えません。

## 注意点
- スナップショットは読み取り専用です。値を変えてもダンジョンは変わりません。
- 接続の `Identifier` は、同じ乱数の種なら全員で同じですが、プラグインのバージョンが変わると変わることがあります。セーブデータには保存しないでください。
- 生成中に断念した通路は、接続に含まれません。
- `Get Grid CRC32` はグリッドだけのチェックサムです。内装、Fixture、ゲームプレイの役割は含みません。

## 関連ページ
- [ADungeonGenerateActor.ja.md](./ADungeonGenerateActor.ja.md)
- [ADungeonRoomSensorBase.ja.md](./ADungeonRoomSensorBase.ja.md)
- [GenerateMinimapTexture.ja.md](./GenerateMinimapTexture.ja.md)
- [ApplyMissionGraph.ja.md](./ApplyMissionGraph.ja.md)
