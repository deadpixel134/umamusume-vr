## [English](README.md) | [한국어](README.ko.md) | [日本語](README.ja.md)

# UmaVR

制作者: [@TBluebox12](https://x.com/TBluebox12)  
支援: [buymeacoffee.com/vrshits](https://buymeacoffee.com/vrshits)

UmaVRは、DMM版『ウマ娘 プリティーダービー』向けの非公式Meta Quest/OpenXR VR Modです。VRコントローラーでゲームUIを操作できます。

Virtual DesktopのVDXR経路で実機検証済みです。現在の公式バージョンは**v0.1.16**です。

[v0.1.16をダウンロード](https://github.com/deadpixel134/umamusume-vr/releases/tag/v0.1.16) · [インストール・更新・削除](docs/ja/INSTALLATION.md) · [操作ガイド](docs/ja/CONTROLS.md)

インストーラーと設定アプリは、初回起動時に Windows の表示言語を使用します。未対応の言語の場合は英語で表示します。選択した言語はこの MOD に保存され、更新後も維持されます。 VR 設定パネルを開き直すと、最後に選択した言語が反映されます。

## 必要環境

Windows 11 x64、DMM版ウマ娘、Meta Questコントローラー、PC OpenXR環境が必要です。実機で確認した構成はDirect3D 11、Virtual Desktop（VDXR）、Localify 1.50.0です。

## VR 6DoFステレオ対応画面

[v0.1.13](https://github.com/deadpixel134/umamusume-vr/releases/tag/v0.1.13)が対応する画面のうち、頭の回転と実際の位置移動に視点が追従することを実機で確認した画面です。

- ホーム — キャラクターと背景が表示されるメイン画面
- ライブ — 対応する公演のステージ画面

育成レースとウマ娘名鑑の全身表示でも立体表示を確認しています。この2画面での物理6DoFは個別検証待ちです。衣装プレビューは試験対応で、立体表示への切り替えと近距離でのモデルの欠けを再検証中です。

## 1. インストール

ゲームを終了し、リリースのAssetsから `UmaVR-v0.1.16.zip` と `.sha256` を取得します。ゲームフォルダーの外に展開し、`UmaVR.Installer.exe` を実行します。`umamusume.exe` のあるフォルダーを選んでインストールします。Localifyが見つからない場合はインストーラーの案内に従って導入し、再読み込みします。

## 2. VRで起動

ヘッドセットをPCに接続し、VDXRセッションを開始してからDMMでウマ娘を起動します。タイトルとメニューは正面パネルに表示されます。対応するライブに入ると頭の動きに合わせてステージを立体視できます。

## 3. 画面と操作

VRの手と対応キャラクターの当たり判定により、触れるとキャラクターが動き、コントローラーが振動します。ゲームを起動する前に、設定ツールでキャラクター接触に関する案内を最後まで読み、初回のみ同意してください。

初期設定では左スティックで移動し、右スティックで30°ずつ回転します。右Gripを押したまま手を動かすと位置を微調整できます。左スティックを短く押して離すとゲームカメラの位置に戻り、0.8秒押すと現在の頭の位置を中心に再設定します。右スティックの押し込みでライブカメラへの追従を切り替えます。

### ヘッドセット内で設定を変える

1. ホームまたはライブで**左Gripを0.8秒長押し**するとVR設定が開きます。短く押して離すと補助パネルの表示だけが切り替わります。パネルを持つ手を変えた場合は、その手のGripを使います。
2. 反対の手で指し、トリガーまたはAで選択します。ゲーム画面では押したまま動かすとドラッグできます。Bで戻ります。左手をポインターにした場合はXで選択、Yで戻ります。
3. **視覚効果**はホームとライブごとにオリジナルとOFFを切り替えられます。スイッチはすぐに反映されます。ライブの片目あたりの描画倍率は **− / +** で5%ずつ調整し、**適用**を選びます。適用せずに閉じると倍率の変更は取り消されます。

[![UmaVR 初期設定 · 操作ガイド](docs/images/vr-controls-dev-ja.png)](docs/ja/CONTROLS.md)

## 4. 設定の変更

PC設定の **ログ → ログを保存する** で記録を切り替えます。**ログフォルダーを開く** で保存場所を表示できます。変更を保存してからゲームを再起動してください。

初期値はOFFです。整理履歴がない場合だけ、初回起動時にこのMODの既存ログを削除して記録をオフにします。その後は更新しても選択が維持されます。設定や画像は削除しません。

ゲームを終了し、`vrmod/tools/UmaVR.Configurator.exe` を開きます。ステージの見かけの大きさはワールドスケール、映像の解像度は両眼の描画倍率で調整します。設定を保存してからゲームを再起動します。

## 5. アップデート

ゲームを終了して `vrmod/tools/UmaVR.Configurator.exe` を開きます。公開版v0.1.16は起動時に新しい公開版を確認します。再確認するには **更新を確認** を選びます。更新を選んで適用すると、ZIPを検証してインストーラーを起動します。

手動で更新するには、[Releases](https://github.com/deadpixel134/umamusume-vr/releases) の新しいZIPをゲームフォルダーの外に展開します。同梱の `UmaVR.Installer.exe` を実行し、既存のゲームフォルダーを選んでインストールします。

[更新手順とエラーの確認](docs/ja/UPDATE.md)

## 削除とロールバック

ゲームを終了し、パッケージのインストーラーから削除またはロールバックを選びます。ユーザー設定は保持され、ファイル復元前にバックアップが確認されます。

## トラブルシューティング

カーソルが動いても選択できない場合は、PCのゲームウィンドウをアクティブにしてください。ヘッドセットに映像が出ない場合は、有効なOpenXRランタイムを確認してからゲームを再起動してください。

## 関連ドキュメント

- [インストール・更新・削除](docs/ja/INSTALLATION.md)
- [使い方](docs/ja/USAGE.md)
- [操作ガイド](docs/ja/CONTROLS.md)
- [設定](docs/ja/SETTINGS.md)
- [アップデート](docs/ja/UPDATE.md)
- [トラブルシューティング](docs/ja/TROUBLESHOOTING.md)
- [リリースノート](docs/ja/RELEASE_NOTES.md)
- [構成](docs/ja/ARCHITECTURE.md)

## 現在の対応範囲

- 検証済み: Windows 11 x64、ゲーム2.30.0、Unity 2022.3.62f2、Direct3D 11、Virtual Desktop VDXR 1.0.10、Localify 1.50.0ローダー経路
- Liveはimmersive stereo/6DoF/VFX/コントローラーに対応します。
- SteamVR OpenXRとMeta Quest Link/Air Linkは暫定対応で、本プロジェクトでは未検証です。

現在のリリースは互換性のある既存`localify.dll`と`config.json`の`externalDlls`ローダーを必要とします。検出されない場合は、インストーラーに表示される[公式Localifyインストール案内](https://github.com/Kimjio/umamusume-localify)を先に確認してください。公開GitHub Releaseには認証なしでアクセスし、再利用可能なGitHub認証情報は配布しません。

## Credits

- [umamusume-localify](https://github.com/Kimjio/umamusume-localify) — UmaVRが使用するLocalifyローダーと`externalDlls`統合の基盤

ゲーム原本、Localifyファイル、ユーザー設定、ログ、ロールバックデータ、ビルド成果物、認証情報はリポジトリに含めません。ソースは[GNU General Public License v3.0 (GPL-3.0-only)](LICENSE)で提供し、配布バイナリに組み込まれた外部コンポーネントには[Third-Party Notices](THIRD_PARTY_NOTICES.txt)とパッケージ内の.NET通知が適用されます。

> UmaVRは非公式ファンプロジェクトであり、ゲーム開発・配信会社とは関係ありません。正規にインストールしたゲームが必要です。
