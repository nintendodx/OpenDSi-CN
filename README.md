# OpenDSi-CN

面向神游 iQue DSi 和 Nintendo DSi 的 [OpenDSi 0.5.8](https://github.com/HorrorPills/OpenDSi/tree/0.5.8) 简体中文版。

<p align="center">
  <img src="cn/home.png" width="32%" alt="中文版首页">
  <img src="cn/games.png" width="32%" alt="NDS 游戏列表中的中日文文件名">
  <img src="cn/settings.png" width="32%" alt="中文版设置页和 CN.9.1 版本号">
</p>
<p align="center">CN.9.1 模拟器截图（从左到右） 首页 · 游戏列表 · 设置</p>

**特别感谢原作者 [HorrorPills](https://github.com/HorrorPills/OpenDSi) 开发并开源 OpenDSi。** 从双屏界面到游戏启动，绝大多数工作都由原作者和上游贡献者完成。我只是在原版基础上用 Codex 做了部分中文化和功能调整。

## 中文版主要功能

- **简体中文界面**　保留原版双屏布局和英文 Nunito 字体，中文采用寒蝉圆黑体。
- **中日文游戏名**　游戏列表支持显示中文和日文文件名，寒蝉圆黑体缺少的字形由 GNU Unifont 补充。
- **NDS 金手指（实验功能）**　在游戏列表按 **START** 选择金手指，可直接使用 TWiLight Menu++ 已有的 `usrcheat.dat`。
- **GBA 即时存档（实验功能）**　游戏中按 **X** 打开中文暂停菜单，可在 5 个存档位中保存或恢复进度。

> **CN.9.1 仍是测试版，测试不充分。** 目前只在模拟器中验证了部分操作，尚未完成真机游戏验证。试用前请备份原启动程序和游戏存档。

**[下载 CN.9.1 测试版（ZIP）](https://github.com/nintendodx/OpenDSi-CN/releases/download/v0.5.8-cn.9.1-beta/OpenDSi-CN-v0.5.8-cn.9.1-beta.zip)** · [发布说明](https://github.com/nintendodx/OpenDSi-CN/releases/tag/v0.5.8-cn.9.1-beta) · [反馈问题](https://github.com/nintendodx/OpenDSi-CN/issues)

<p align="center">
  <img src="cn/cn-cheat.png" width="61%" alt="模拟器预览，NDS 金手指列表和选项">
  <img src="cn/slots.png" width="30%" alt="模拟器预览，GBA 暂停菜单和即时存档位">
</p>
<p align="center">模拟器截图 · 左侧为 NDS 金手指菜单，右侧为 GBA 即时存档菜单</p>

## 安装与升级

需要一台能运行自制软件的 DSi 和一张机身 SD 卡。安装包不含游戏、BIOS、存档或金手指数据库。

**先备份原启动程序、整个 `/OpenDSi/` 目录和所有 `.sav`、`.gst` 文件。** 旧版即时存档能否在新版恢复，尚未经过真机验证。升级中文版请使用本仓库的发布包，内置在线更新指向英文原版。

1. 下载并解压 `OpenDSi-CN-v0.5.8-cn.9.1-beta.zip`。
2. 将解压后的文件和目录复制到 SD 卡根目录。合并同名目录，保留已有存档。
3. 按下表核对启动程序和字库的位置，并将游戏放入对应目录。
4. 在 Unlaunch 或现有启动器中手动运行 `OpenDSi-CN9.1.nds`。
5. 在首页按 **START** 打开设置，确认右上角显示 `CN.9.1`。

| SD 卡路径 | 用途 |
| --- | --- |
| `/OpenDSi-CN9.1.nds` | 中文版启动程序 |
| `/OpenDSi/round.cnf` | 中文菜单和中日文游戏名所需的字库 |
| `/roms/nds/` | NDS 游戏 |
| `/roms/gba/` | GBA 游戏 |
| `/_nds/TWiLightMenu/extras/usrcheat.dat` | NDS 金手指数据库，可选 |

复制文件不会更改默认开机程序。确认能正常启动后，如需开机直接进入中文版，可在 Unlaunch 中将无按键启动项设为 `OpenDSi-CN9.1.nds`。要回退，请将启动项改回原程序，必要时从备份恢复文件。

## 常用按键

| 所在页面 | 按键 | 操作 |
| --- | --- | --- |
| 首页 | **START** | 打开设置，查看版本号 |
| 游戏列表 | **方向键** / **A** | 选择游戏 / 启动游戏 |
| 游戏列表 | **X** | 收藏或取消收藏 |
| NDS 游戏列表 | **START** | 打开所选游戏的金手指菜单 |
| GBA 游戏中 | **X** | 暂停游戏，打开即时存档菜单 |
| 游戏中 | 长按 **L + R + START + SELECT** | 退出游戏并重启主机，返回默认启动程序 |

### NDS 金手指

如果 SD 卡上已有 TWiLight Menu++ 的 `usrcheat.dat`，可直接使用上表路径中的文件。

1. 在 NDS 游戏列表中选中游戏，按 **START**。
2. 用方向键选择条目，按 **A** 打开分组或切换选项。
3. 按 **B** 逐级返回并保存选择。
4. 回到游戏列表后按 **A** 启动游戏。

启动器用游戏 ID 和 ROM 文件头的 CRC 校验值匹配数据库。同名游戏的不同地区版、修订版或汉化版可能匹配不到同一组代码。即使能显示选项，部分指令也可能无效。

### GBA 即时存档

**读档前请单独备份普通存档 `.sav`。** 读取较早的即时存档后，如果游戏再次写入普通存档，普通存档的进度也可能回退。首次测试建议选用空位。

请在 SD 卡上至少留出 2 MB 可用空间。即使只选择「继续游戏」，程序也会短暂写卡并重新加载游戏。请等画面恢复后再操作。

1. 在游戏中按 **X** 暂停。**R** 键仍用于游戏操作。
2. 选择存档或读档，再用方向键从 5 个存档位中选择一个。
3. 按 **A** 确认。覆盖已有存档前，请核对存档位。
4. 按 **B** 返回上一级，或从暂停菜单继续游戏。

即时存档以 `.gst` 文件保存在 `/OpenDSi/` 下。文件名与游戏 ID 和游戏路径有关。移动游戏或修改文件名后，如果原来的存档位变空，请先恢复游戏原来的路径和文件名。

## 常见问题

| 提示或现象 | 处理方法 |
| --- | --- |
| 启动时显示 `Font unavailable` | 从同一版本的 ZIP 中重新复制 `/OpenDSi/round.cnf`，然后重启。检查 SD 卡根目录下是否多套了一层解压目录。 |
| 显示「路径过长」 | 缩短目录名或文件名，使完整路径不超过 255 字节。一个汉字通常占用多个字节。 |
| 显示「未找到 usrcheat.dat」 | 核对数据库路径和扩展名，确认复制的是解压后的 `.dat` 文件。 |
| 显示「此版本没有匹配的金手指」 | 核对游戏地区和版本，确认数据库包含该版本的代码。 |
| 即时存档显示「读取失败」 | 保留原文件，尝试其他存档位。若存档来自旧版，请用备份的原程序尝试恢复。 |
| 退出游戏后进入其他菜单 | 检查 Unlaunch 的默认启动项。退出组合键会重启主机。 |

如需[提交问题](https://github.com/nintendodx/OpenDSi-CN/issues)，请附上设置页版本号、机型、启动方式、游戏名称及版本、复现步骤和屏幕提示。请勿上传游戏或私人存档。

## CN.9.1 更新与测试范围

- 将版本号移到设置页右上角，首页保留操作提示。
- 退出 GBA 暂停菜单时清空下屏，避免恢复游戏后仍显示菜单。保留 CN.9 的中文暂停菜单和心跳修复，默认开启动态编译。
- 启动时检查字库长度和索引。字库缺失或损坏时，英文提示会指出需要恢复的文件。
- 启动、收藏或删除游戏前检查路径长度，防止按截断后的路径操作。读取最近记录和收藏时跳过超长行。

上游 0.5.7 和 0.5.8 对 NDS 兼容性、读盘速度和 GBA 音画的改动见[更新记录](CHANGELOG.md)。

| 测试项目 | 模拟器中的结果 |
| --- | --- |
| 菜单待机 | 首页、设置、NDS 列表和 GBA 列表各静置 10 分钟，未观察到自动重启。 |
| GBA 启动 | 检查了 15 款游戏的启动阶段，未覆盖完整游戏流程。 |
| GBA 即时存档 | 5 个存档位均完成写入和读取，损坏的测试存档被拒绝加载。 |
| NDS 金手指 | 已验证数据库匹配和菜单操作。模拟环境在向 NDS 游戏移交控制时停滞，尚未验证游戏内效果。 |

## 从源码构建

中文版以 [HorrorPills/OpenDSi](https://github.com/HorrorPills/OpenDSi) 的 `0.5.8` 标签（`8e55110`）为基础。`main` 跟踪上游，`develop` 用于中文版开发，`release/0.5.8-cn` 用于维护测试版。要构建本页对应的版本，请检出 `v0.5.8-cn.9.1-beta`。

按[上游构建说明](README.upstream.md)准备 BlocksDS 和 Wonderful GCC，另需 GNU Make、Python 3、Pillow 和 fonttools。已测试的 GCC 版本为 16.2.0。当前工具链不提供线程等待标记，部分卡死诊断沿用原有的备用逻辑。

在干净的工作目录中，按本机安装路径修改 `env.sh`。首次构建 dswifi 需要联网下载源码。在仓库根目录执行以下命令。

```sh
source env.sh
bash third_party/dswifi_ipv4/build.sh
DEFINES=-DLIBNDS_DEFAULT_TIMER_RTC=3 make -C src -j6 OpenDSi.nds
python3 cn/make_font.py
python3 cn/package.py
```

生成的安装包位于 `dist/OpenDSi-CN-v0.5.8-cn.9.1-beta.zip`。字库脚本使用仓库随附的两款 OFL 字体生成 16、13 和 11 像素的点阵字形。中文优先使用寒蝉圆黑体，缺字由 GNU Unifont 补充，英文保留 Nunito。

## 许可与署名

本项目按 [GPL v3](LICENSE) 发布，不提供担保。中文版由 nintendodx 于 2026 年 12 月 31 日修改，与任天堂、神游及上游维护者无隶属关系。

[第三方许可声明](THIRD_PARTY_LICENSES.txt) · [寒蝉圆黑体许可](cn/ChillRound-OFL.txt) · [GNU Unifont 来源与许可](cn/CJK-LICENSE.txt)
