SO-SHO / 2027-01-01

接続が切れる・同じ文字が入り続ける現象への対策版です。左右の両方を書き込んでください。
・送信出力を+8dBmに引き上げました。
・PC接続中のアドバタイズ間隔を約1秒にしました。
・処理用スタックを拡大しました。
・未接続の間は10秒ごとに接続待ちを立て直します。
無操作30分で省電力へ移行し、ボール操作かキー入力で復帰します。
日本語キー・F13〜F24の保存修正も含みます。キー割り当ての初期化は不要です。

Fix for dropped links and repeating keys. Flash BOTH halves.
Transmit power +8 dBm, slower advertising while connected, larger stacks,
and advertising is rebuilt while disconnected. No settings reset is required.

SHA-256
Right: 844a873a55c82f4deb19508af45c5af2957d8090ff771da2088efe5f4fb60006
Left: 215733119bfd2c73ca4790e574dbd78127a81fbf79e607a23867df1e0186aecb
