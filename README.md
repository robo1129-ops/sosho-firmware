# SO-SHO ファームウェア

日本語 | [English](README.en.md) | [简体中文](README.zh-CN.md) | [한국어](README.ko.md) | [ไทย](README.th.md) | [Español](README.es.md) | [Deutsch](README.de.md)

エレキットの無線分割キーボード SO-SHO 用の ZMK 構成です。標準構成は、右側が Central＋トラックボール、左側が Peripheral＋トラックパッドです。

キー割り当ては [Webキーマップエディター](https://robo1129-ops.github.io/sosho/) で変更します。

## 配布中の版

[左右のUF2をまとめたZIP（2027-01-04）](https://raw.githubusercontent.com/robo1129-ops/sosho-firmware/main/downloads/sosho-tap-dance-r-trackball-l-trackpad-20270104.zip) ／ Webアプリからの直接書き込みにも対応しています。

| 側 | 版 | 内容 |
|---|---|---|
| 右 | 2027-01-04 | 接続の安定化、Bluetoothでのキーマップ編集、タップダンス |
| 左 | 2027-01-02 | 外周スクロール |

## 左トラックパッド

| 操作 | 動き |
|---|---|
| 中央側から指を動かす | ポインター移動 |
| 外周に触れて縁に沿って回す | スクロール（時計回りで下、反時計回りで上） |
| スクロール中に指が内側へ寄る | 指を離すまでスクロール |
| 軽くタップ | 左クリック |
| タップ直後に触れて動かす | ドラッグ |

## キーと省電力

- レイヤー0〜9は通常用、10はスクロール用です。
- 初期配列では、J+Kで左クリック、K+Lで右クリック、J+Lで中クリックです。
- タップ／ホールドの判定は280msです。タップ直後（300ms以内）の同じキーの長押しは、タップ側のキーの連続入力になります。
- エンコーダーは左右・回転方向・レイヤーごとに割り当てできます。初期値は左が横スクロール、右が縦スクロールです。
- 無操作30分で省電力に入り、ボールを動かすかキーを押すと復帰します。深いスリープは初期状態で無効です（Webアプリで変更できます）。
- Bluetoothの送信出力は +8dBm です。

## 書き込み

1. 書き込む側だけをUSBでつなぎ、リセットボタンを2回押します。
2. 「XIAO-BOOT」ドライブに、その側のUF2をコピーします。左右を間違えないでください。
3. ドライブが消えれば再起動しています。文字入力とポインターを確認してください。

キー割り当ては引き継がれます。`settings_reset` は設定を消すためのもので、通常の更新では使いません。

## ビルド

Python、west、CMake、Ninja、Arm GNU Toolchain が必要です。詳しくは [windows-build](windows-build/README.md) を参照してください。

```powershell
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -SleepMode off
.\windows-build\build-windows.ps1 -Shield sosho_L_trackpad -SleepMode off
```

ほかに `sosho_R_trackpad`、`sosho_L_trackball`、`sosho_R_none`、`sosho_L_none` がありますが、配布中の版には含まれず、実機確認もしていません。

## 現状の制限

- GitHub Actions の自動ビルドは失敗しています。配布中のUF2はローカルでビルドしたものです。
- Releases の `latest` は2026年11月の古い版です。上のZIPを使ってください。
- Bluetooth接続の対策は入れていますが、不具合の原因は再現できておらず、長期間の安定性は未確認です。

## ライセンス

各ファイルの記載に従います。配線の参考資料は [SO-SHOのFAQ](https://elekit.co.jp/support/faq/5255) です。
