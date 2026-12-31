# OpenDSi-CN

神游 iQue DSi / Nintendo DSi 的简体中文游戏启动器。基于 [HorrorPills/OpenDSi 0.5.8](https://github.com/HorrorPills/OpenDSi/tree/0.5.8)，由 nintendodx 独立维护。


## 本版更新

**v0.5.8-CN.9.1 本地测试版**　在设置页右上角查看版本号。首页只保留操作提示。

- 关闭即时存档菜单后清空下屏，避免游戏恢复后仍显示旧菜单。
- 启动时检查中文字库的长度和索引。若缺失或不可用，英文提示会指出需要恢复的文件。
- 对长度超过 255 字节的游戏路径给出提示，避免按截断的文件名启动、收藏或删除游戏。读取最近记录和收藏时跳过超长行。
- 延续 CN.9 的中文暂停菜单和心跳修复。GBA 默认开启动态编译，R 键保留游戏内用途。
- 按 X 暂停，A 选择五个存档位之一，B 返回或继续。继续游戏也需短暂写卡并重新加载。请至少留出 2 MB 空间。
- 读取时分块恢复，覆盖前确认。请备份普通存档，读档后游戏再次写入可能让普通存档回退。测试中请使用空位。

同步 [0.5.7 和 0.5.8 更新](CHANGELOG.md)，改进 NDS 游戏兼容性、读盘速度和 GBA 音画。当前工具链不提供线程等待标记，部分卡死诊断使用原有回退逻辑。升级前请备份 .sav 和 .gst 文件，旧版即时存档的跨版本恢复未经实机验证。

## 安装与回退

1. 需要能运行自制软件的 DSi。先备份 SD 卡上的原启动程序、OpenDSi 文件夹和游戏存档。
2. 使用本地构建的 **OpenDSi-CN-v0.5.8-cn.9.1-beta.zip**。把压缩包里的目录合并到机身 SD 卡根目录。保留 `/OpenDSi/round.cnf`，缺少字库会导致中文无法显示。
3. 从 Unlaunch 或已有启动器手动运行 `OpenDSi-CN9.1.nds`。测试版使用独立文件名，不改变默认开机设置。游戏放在 `/roms/nds/` 和 `/roms/gba/`。
4. 回退时重新启动原来的程序，必要时恢复备份。内置在线更新面向原版，中文版请从本仓库下载更新。

## 操作

- 游戏列表支持中日文文件名。中文用寒蝉圆黑体，缺字由 GNU Unifont 补充，英文保留 Nunito。
- 选中 NDS 游戏按 **START**。按 A 切换，B 逐级返回并保存。可选数据库放在 `/_nds/TWiLightMenu/extras/usrcheat.dat`，部分指令及修改版游戏不支持。
- 同时按 **L + R + START + SELECT** 退出游戏。

![NDS 金手指模拟预览](cn/cn-cheat.png)

## 测试范围

本版通过 ARM 模拟测试，覆盖数据库匹配、菜单、状态序列化与恢复、文件校验。尚未完成真机游戏验证。读档后游戏再次写入可能改变普通存档，请保留独立备份。报告问题时请注明机型、启动方式、游戏版本和复现步骤，请勿上传游戏或私人存档。

## Development

Unofficial Simplified Chinese fork of OpenDSi. Based on upstream tag 0.5.8 (8e55110). Modified 2026-12-31 by nintendodx. Changes include CJK rendering, localized UI, experimental NDS cheats and an on-screen build label and experimental GBA state slots. This beta has only been tested under emulation.

`main` tracks upstream. `develop` contains Chinese development. `release/0.5.8-cn` is the beta maintenance branch.

### Build

Use a fresh checkout with the [upstream toolchain](README.upstream.md), BlocksDS and Wonderful GCC (tested with GCC 16.2.0), GNU Make, Python 3, Pillow and fonttools. From the repository root, configure env.sh for your installation, then run

```sh
source env.sh
bash third_party/dswifi_ipv4/build.sh
DEFINES=-DLIBNDS_DEFAULT_TIMER_RTC=3 make -C src -j6 OpenDSi.nds
python3 cn/make_font.py
python3 cn/package.py
```

The font build uses the two included OFL fonts. [ChillRoundGothic license](cn/ChillRound-OFL.txt) · [GNU Unifont source and license](cn/CJK-LICENSE.txt). The generated bitmap combines 16, 13 and 11 pixel glyphs. The archive excludes games, BIOS, saves and cheat databases.

[GPL v3](LICENSE) · [Third-party notices](THIRD_PARTY_LICENSES.txt). No warranty. Unaffiliated with Nintendo, iQue or the upstream maintainers.
