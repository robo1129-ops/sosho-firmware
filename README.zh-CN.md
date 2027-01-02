# SO-SHO 固件

[日本語](README.md) | [English](README.en.md) | 简体中文 | [한국어](README.ko.md) | [ไทย](README.th.md) | [Español](README.es.md) | [Deutsch](README.de.md)

ELEKIT 无线分体键盘 SO-SHO 的 ZMK 配置。标准配置为右侧 Central＋轨迹球，左侧 Peripheral＋触摸板。

按键分配请用[网页键位编辑器](https://robo1129-ops.github.io/sosho/)修改。

## 当前发布版

[包含左右 UF2 的 ZIP（2027-01-04）](https://raw.githubusercontent.com/robo1129-ops/sosho-firmware/main/downloads/sosho-tap-dance-r-trackball-l-trackpad-20270104.zip)。网页应用也可直接写入。

| 侧 | 版本 | 内容 |
|---|---|---|
| 右 | 2027-01-04 | 连接稳定性、蓝牙键位编辑、多击（Tap Dance） |
| 左 | 2027-01-02 | 外圈环形滚动 |

## 左侧触摸板

| 操作 | 效果 |
|---|---|
| 从内侧区域移动 | 移动指针 |
| 触摸外圈并沿边缘画圈 | 滚动（顺时针向下，逆时针向上） |
| 滚动中手指移向内侧 | 抬起前保持滚动 |
| 轻触 | 左键单击 |
| 轻触后立即按住移动 | 拖动 |

## 按键与省电

- 第 0–9 层为常用层，第 10 层为滚动层。
- 默认键位中 J+K 为左键，K+L 为右键，J+L 为中键。
- 点按/长按判定为 280ms。点按后立即（300ms 内）长按同一键会连续输入点按键。
- 旋钮可按左右、旋转方向和层分别设置。默认左侧横向滚动，右侧纵向滚动。
- 闲置 30 分钟进入省电，转动轨迹球或按键即恢复。深度睡眠默认关闭（可在网页应用中修改）。
- 蓝牙发射功率为 +8dBm。

## 写入

1. 只用 USB 连接要写入的一侧，按两次复位键。
2. 将该侧的 UF2 复制到 `XIAO-BOOT` 驱动器，请勿弄错左右。
3. 驱动器消失表示已重启。请确认输入和指针。

按键分配会保留。`settings_reset` 用于清除设置，正常更新时不使用。

## 构建

需要 Python、west、CMake、Ninja 和 Arm GNU Toolchain，详见 [windows-build](windows-build/README.zh-CN.md)。

```powershell
.\windows-build\build-windows.ps1 -Shield sosho_R_trackball -SleepMode off
.\windows-build\build-windows.ps1 -Shield sosho_L_trackpad -SleepMode off
```

另有 `sosho_R_trackpad`、`sosho_L_trackball`、`sosho_R_none`、`sosho_L_none`，但不包含在当前发布版中，也未经实机验证。

## 目前的限制

- GitHub Actions 自动构建目前失败，发布的 UF2 为本地构建。
- Releases 中的 `latest` 是 2026 年 11 月的旧版本，请使用上面的 ZIP。
- 已加入蓝牙对策，但故障从未复现，长期稳定性尚未确认。

## 许可证

见各文件中的声明。接线参考：[SO-SHO FAQ](https://elekit.co.jp/support/faq/5255)。
