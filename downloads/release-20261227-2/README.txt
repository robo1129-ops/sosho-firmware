SO-SHO / 2026-12-27 (2)

Bluetooth接続が切れたあと、再起動するまで戻らないことがある問題への対策版です。
・未接続の間は10秒ごとにBluetoothの接続待ち（アドバタイズ）を立て直します。
・接続したままキー入力が約3秒送れない場合は、いったん切断して再接続させます。
・送信が混み合ったときにマウスの最新の操作が捨てられる不具合を直しました。
原因は実機で特定できていないため、再発しないことは未確認です。
日本語キー・F13〜F24の保存修正（同日の前版）も含みます。
書き込みが必要なのは右側（Central）だけです。左側は前回版と同じです。
キー割り当ての初期化と再ペアリングは不要です。

Recovery for Bluetooth drops that previously needed a keyboard restart:
advertising is rebuilt every 10 s while disconnected, a link that accepts no
key reports for about 3 s is dropped so the host reconnects, and a full mouse
queue no longer discards the newest report. The root cause was not reproduced.
Only the right (Central) half needs flashing. No settings reset is required.

SHA-256
Right: 47FDD99325C970A5E3CEC6BEBCDD626A4649C3EB59297EAA82E83D6235B6F806
Left: 85F866C9E847CA46A9FB36284821341ACA56F82D4968DFEB471BA866AA0ECFE6
