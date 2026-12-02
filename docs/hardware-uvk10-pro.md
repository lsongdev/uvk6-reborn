# 泉盛 UV-K10 Pro 硬件事实

> 资料整理：2026-12-02。对象为 **Quansheng UV-K10 Pro**（不是 UV-K6 Pro，也不是普通 UV-K10）。本文是一份**与任何固件项目无关的整机硬件资料**：规格、实际器件线索、接口/存储、原理图及固件逆向证据、未知事项。它不是适配计划、刷机说明或本机实测报告。

## 0. 证据分级和适用范围

本文严格区分以下证据，**不能把商品宣传、软件支持、原理图标注和实机测量混为一谈**：

- **A — 厂商或固件作者直接资料**：泉盛产品/应用资料、第三方固件作者针对该机型的实际安装说明。厂商标称值不等于独立仪表测量。
- **B — 可追溯的原厂固件静态分析 / 指令重放 / 第三方 K10 专属板级映射**：足以提出 MCU 侧信号映射，但不等于测量 PCB 走线、读到器件丝印，也不自动适用于其他批次。
- **C — 机主报告、卖家资料、二次拆机报道**：可作为型号和规格线索，需要明确说明来源。
- **D — 未确认**：缺少 K10 Pro 专属原始证据，不从 K5/K6/K1 移植猜测。

关键参考有 [泉盛产品入口](https://qsfj.com/products/11145)（网页为动态加载，直接抓取可能为空）、[泉盛写频 App 隐私政策](https://qsfj.com/privacy-policy.html)、[Ham Imports 对厂商宣传/数据表的整理](https://hamimports.com/radio/quansheng-uv-k10-pro/)、[IJV Firmware V6 官方安装文档](https://ijvradio.com/manual/v6/en/inizio.html)、[guanzi008 对原厂 K10 Pro 固件的逆向研究](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/hardware-research.md)及 [qshosfw K10 Pro 板级定义](https://github.com/qshosfw/kern/blob/main/src/board/uv-k1/src/pins/k10_pro.rs)。

**证据边界**：整理时没有持有/拆解本台 UV-K10 Pro，也没有读取目标设备的芯片丝印、USB 枚举、JEDEC ID、Bootloader hello 或射频测量值。下文写“原厂固件观察”时指公开研究者对指定二进制的分析，**不代表本文作者重新完成该逆向实验**。2026-12-02，设备所有者另行明确确认：**该机采用单色像素显示屏和可调彩色背光**。此项是所有者直接确认的整机外观/功能事实；像素精确分辨率、液晶驱动 IC、RGB 三路电气引脚和 PCB 走线仍依赖下面的固件研究及实机核验。

## 1. 型号、硬件配置与可选件

UV-K10 与 UV-K10 Pro 是同一产品系列，但**不可把产品名称当作已验证的 PCB/BOM 编号**。

| 销售配置 | GNSS / APRS | SI4732 短波接收 | 蓝牙写频 | 证据 |
| --- | --- | --- | --- | --- |
| Basic（基础版） | 未配置 | 未配置 | 宣传支持 | A/C：厂商发布内容的转述 |
| GPS（定位版） | 配置 GPS/APRS | 未配置 | 宣传支持 | A/C |
| Full（全功能版） | 配置 GPS/APRS | 配置 SI4732 | 宣传支持 | A/C |
| IJV V6 所称 `UV-K10 PRO` | 固件按有 GPS 处理 | 固件按有 SI4732 处理 | 支持 | A：**IJV 的固件基型定义**，不等于所有商家标成 Pro 的实物都焊装齐全 |

来源：[Ham Imports：Three versions](https://hamimports.com/radio/quansheng-uv-k10-pro/)、[IJV V6：Choose the right base](https://ijvradio.com/manual/v6/en/inizio.html)。IJV 同页特别指出 K10 与 K10 Pro 在 RadioManager 中共用机型分组、首次需手动选 Pro；这只能说明其软件识别策略，**不能据此断定整机硬件全同**。

**实机识别最小信息**：机身标签/包装版本、原厂固件版本、Bootloader 版本、PCB 修订号、GPS/SI4732/存储器的器件或模块丝印；不能凭颜色、菜单是否显示 GPS、是否能收到 FM 或只有“Pro”字样定版。

## 2. 厂商公布的整机规格（标称、非实测）

以下大部分来自厂商资料的公开整理及销售资料 [Ham Imports](https://hamimports.com/radio/quansheng-uv-k10-pro/)、[RigReference](https://rigreference.com/rigs/6854-quansheng-uv-k10-pro)、[SHJ](https://tiengu.com/product/quansheng-uv-k10-pro-single-radio/)；不同上市 SKU/地区、认证版本可能不同。

| 类别 | 公布参数 | 说明 |
| --- | --- | --- |
| 对讲发射 | VHF **136–174 MHz**；UHF **350–490 MHz** | 是厂商/渠道列出的覆盖范围，**不是任意频率合法发射许可** |
| 主接收 | 约 **30–580 MHz** | 是整机常规标称范围，不等同于 RF 芯片的理论调谐上限 |
| 扩展接收 | Full/SI4732 机型增加 **153 kHz 起**的 LW/MW/SW 接收 | 接收频段应按 SI4732 的各模式有效范围分别验证；不应理解为 0.153–580 MHz 全范围连续、所有模式有效 |
| 发射功率 | 最高标称 **10 W**，H/M/L 档 | 10 W 为上限宣传值；实际各频段/各档位功率、持续 TX 热性能待测 |
| 信道带宽 | 12.5 / 25 kHz | FM 对讲；与广播 WFM 或 SI4732 AM/SSB 不同 |
| 频道 | **999** 个标称存储信道 | 软件规格不等于 NOR 物理组织方式 |
| 空中协议/功能 | CTCSS/DCS、DTMF、5-tone、VOX、扫频/测频、双守候；选配 APRS | 能力/实现受版本及固件影响，不能倒推出内部芯片种类 |
| 屏幕 | 标称 **1.44 英寸**，可调 RGB 颜色，开机图可定制 | **注意第 5 节：现有原厂固件证据表明像素为单色，RGB 是背光，不是 RGB 像素屏** |
| 电池 | 标称 **7.4 V / 2500 mAh** 锂电池组 | 充电与保护 IC、热敏/电池量测结构未确认 |
| 充电 | 机身 USB-C、电池 USB-C；可选座充 | 两个 Type-C 的数据线能力不能互相推断 |
| 音频功率 | 标称扬声器输出不小于 **0.5 W** | 不代表已验证实际音质、底噪或功放器件 |
| 尺寸 / 重量 | 约 **107.9 × 54.9 × 36.7 mm** / **271 g** | 公布测量条件为不计顶部旋钮、天线/背夹，具体以产品规格表为准 |
| 操作环境 | **−20～+60 °C**；频率稳定度标称 **±1 ppm** | 规格宣称，尚无温漂及计量测试 |

**射频数值细节（仍属标称）**：发射电流不高于 2.5 A、FM 最大频偏 25 kHz 信道下不高于 5 kHz、12.5 kHz 下不高于 2.5 kHz；厂商整理资料给出 FM 接收灵敏度约 −121/−123 dBm（12 dB SINAD）及广播 WFM −110 dBm（20 dB SINAD）。这些数字仅用于记录宣传基线，不能替代实机测试。参见 [Ham Imports](https://hamimports.com/radio/quansheng-uv-k10-pro/) 与 [RigReference](https://rigreference.com/rigs/6854-quansheng-uv-k10-pro)。

## 3. 核心芯片、存储和模拟链路

本节首先列来源明确的**型号线索**，再列尚未直接读到实物丝印的部分。

| 子系统 | 当前可用硬件线索 | 证据级别与边界 |
| --- | --- | --- |
| 主 MCU | **Puya PY32F071 系列**；K10 专属开源板级文件进一步标成 **PY32F071C1** | **B**：原厂固件布局/外设指令和第三方声称核对原理图的引脚表；本文未验丝印和封装后缀 |
| MCU 程序/运行内存 | PY32F071 相关配置按 **128 KiB 内置 Flash、16 KiB SRAM** 分析 | **B**：芯片家族与样本布局；不是每个封装/后缀或每台机器的直接实测 |
| 主窄带收发 RF | **BK4829** | **B/C**：K10 专属板级工程按 BK4829 定义三线控制；另一逆向项目记录机主确认为 BK4829；单凭 BK4819/BK4829 相似控制时序不能自动识别器件 |
| 广播 FM | **BK1080** | **B/C**：K10 逆向报告的机主器件清单 + 板级工程 I²C 映射；需实机核对实际是否和 SI4732 同时焊装 |
| LW/MW/SW 广播 | **SI4732-A10**（全功能/选配） | **A/B/C**：厂商配置说明、IJV K10 Pro 基型、原厂固件接口和第三方板级记录互相支持 |
| 外部程序/数据存储 | **25Q32，32 Mbit = 4 MiB** 的 SPI NOR 线索 | **B/C**：K10 逆向研究注明机主提供密度，原厂指令支持 SPI NOR；**不是**本文 JEDEC/SFDP 读回或 K10 所有 SKU 均相同的证明 |
| 音频功放 | **LM4898 / LN4898** 线索（不同研究的写法不一致） | **B/C**：逆向项目机主报告 LM4898，另一板级工程注释 LN4898；**两者不能直接当作同一确定料号** |
| 其他器件 | **CS6150XC**（有机主丝印报告） | **C/D**：功能与原理图角色尚未可靠确认，暂不命名为电源/音频/射频芯片 |

来源：[guanzi008 硬件核验](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/hardware-research.md)、[guanzi008 MCU/接口记录](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/pinmap.md)、[qshosfw K10 板级引脚表](https://github.com/qshosfw/kern/blob/main/src/board/uv-k1/src/pins/k10_pro.rs)、[qshosfw K10 BSP](https://github.com/qshosfw/kern/blob/main/src/board/uv-k10pro/src/lib.rs)。

### 3.1 内部 Flash、Bootloader 与外部 NOR

- 第三方 K10 专属 BSP 使用 **应用基址 `0x08002000`，预留 8 KiB Bootloader**，并提到 K10 Bootloader 字符串 `8.01.10`；一份原厂分析使用的固件标识是 **`K10PRO_ENG_v8.02.16`**。这是**样本/板级工程证据**，不能保证每台 K10 Pro 的启动版本、向量基址或写保护完全相同。
- 25Q32 的 **32 Mbit** 换算是 **4,194,304 字节（4 MiB）**；与 MCU 内部 128 KiB Flash、16 KiB RAM 是三个不同资源。若设备实际配备不同密度或芯片，应以 JEDEC/SFDP 及实物读回为准。
- 公开的原厂固件分析记录了 SPI NOR 的读状态、页编程及扇区擦除行为。**物理总容量、应用可写范围、用户数据区、校准区、模块数据区和 Bootloader 保护区互不等价**；不能因为“有 4 MiB”就对整片存储任意擦写。
- IJV V6 确实将可加载模块存于固件之外的较大存储区，并通过 RadioManager 管理；但其说明没有给出 K10 Pro 全部物理分区地址，因此**不能从 V6 的模块功能倒推精确分区表**。参见 [IJV V6](https://ijvradio.com/manual/v6/en/inizio.html)。

### 3.2 接收路径与天线

- **BK4829**：窄带 FM 收发的主候选 RF 器件；与外部功放、滤波器、PTT、收发切换的真实连接需以 K10 PCB 证据核实。**没有可靠依据确认可直接采用 UV-K6 的 BK4819 全部寄存器及 PA 校准值**。
- **BK1080**：广播 FM 路径候选，不能因为驱动存在就推断每个 SKU 有独立 BK1080。
- **SI4732**：全功能版本的 AM/短波/广播接收能力。SSB 属于驱动/补丁能力范畴；**芯片公开基础能力与整机实际安装的 patch 不能混淆**。广播 FM、HF AM、SSB 接收能力不能用“连续全频段”概括。
- 渠道资料称 Full 版有独立的低频/HF 天线接口（顶端标注约 **0.153–18 MHz**）。待确认该接口的 SMA 机械规格、接收输入接线和与 VHF/UHF 天线的隔离方式。来源：[Ham Imports](https://hamimports.com/radio/quansheng-uv-k10-pro/)。
- 额定发射频段/功率属于整机射频前端和校准结果，**不由 BK 芯片标称调谐范围单独决定**。

## 4. GNSS、APRS 与蓝牙

### 4.1 GNSS

K10 Pro 全功能或 GPS 配置的 GNSS/APRS 为厂商公开功能；一份机主器件清单提供：

- GNSS 模组 **ATGM336H-5N31**（厂商资料命名可见 `ATGM336H-5N-31`），涉及 GPS/QZSS 与北斗组合；**不能把 ATGM336H 整个家族的其他星座能力套用给该后缀**。
- GPS 天线约 **10 × 10 mm**；另有 32.768 kHz 晶体 `SMD3215-2P` 的报告。**尺寸、标称晶振频率不构成对具体供电、PPS、时钟归属的验证**。
- [qshosfw K10 专属文件](https://github.com/qshosfw/kern/blob/main/src/board/uv-k10pro/src/lib.rs)描述 GNSS 可能与 Kenwood K 口复用 **USART1（PA9/PA10）**，由模拟开关/射频芯片 GPIO 管理。此为**第三方自称原理图核对后的映射**，尚未单独读取实物测线。

**APRS 与 GNSS 不是同一种硬件**：GNSS 给出位置/时间；APRS 还依赖音频基带/数据调制、收发控制与协议。原厂应用文档允许手机经蓝牙把位置同步给 UV-K10 Pro（协议机型标识 **K8**），所以“能显示/发送坐标”本身不能证明当下正在使用板载 GNSS。[泉盛应用政策](https://qsfj.com/privacy-policy.html)。

### 4.2 蓝牙和 USB

- 两个 K10 机型都宣称支持蓝牙编程；第三方机主资料标注蓝牙 SoC 为 **PHY6235SC**（PhyPlus，BLE 5.4 / RISC-V 家族），但**完整模块后缀、天线、供电及是否所有批次相同**未实机复核。
- [qshosfw K10 专属 BSP](https://github.com/qshosfw/kern/blob/main/src/board/uv-k10pro/src/lib.rs)标注 **USART3：PB10 TX / PB11 RX，115200 8N1**，连接蓝牙器件；[BLE 协议参考实现](https://github.com/qshosfw/kern/blob/main/src/board/uv-k10pro/src/ble.rs)描述其控制报文。该映射应与实际串口波形、原厂模块数据表交叉验证。
- 另一独立的 [K10 专用网页写频研究](https://github.com/guanzi008/uv-k10pro-web/blob/main/docs/hardware-profile.md)由官方手机 App 的 K8 协议路径观察到 BLE GATT 服务 **`0xFF12`**、写特征 **`0xFFF2`**、通知特征 **`0xFFF3`**。这是**特定 App/样本协议证据**，不保证所有固件都开放相同 GATT 或吞吐能力。
- 机身 USB-C 具有刷机/数据功能的直接证据（见第 7 节），电池 USB-C 已知是充电口；**不能把两只 Type-C 都标成数据接口**。USB-C 是物理插头形状，不自动证明具体设备类、原生 USB/桥接方式、Vendor ID 或 Bootloader 协议。

来源：[guanzi008 蓝牙硬件分析入口](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/bluetooth-hardware.md)、[qshosfw BLE 实现](https://github.com/qshosfw/kern/blob/main/src/board/uv-k10pro/src/ble.rs)、[IJV V6 USB BT 模块说明](https://ijvradio.com/manual/v6/en/inizio.html)。

## 5. 屏幕、RGB 背光与键盘（重要：区分像素和彩色背光）

商家描述“**1.44 英寸 RGB 彩色 LCD**”，但对 K10 Pro 原厂固件 `K10PRO_ENG_v8.02.16` 的公开指令分析给出的数据通路是：

- **显示缓冲：128 × 64、1 bit/pixel，总计 1024 B（8 页 × 128 列）**；
- **SPI1 发送单色页数据**，初始化字节符合 **ST7565R / ST7567 兼容命令族**；尚未由屏幕模组丝印唯一确认控制器；
- **RGB 是红绿蓝三路独立 PWM 背光**，并非原厂帧缓冲具有 16/18/24 bit 彩色像素。

**机主已明确确认“单色显示屏 + 彩色背光”的组合**，因此这一基本显示类型不再作为仅凭逆向推断的待确认结论。**128×64 的具体分辨率、ST7565R/ST7567 兼容命令、三路 PWM 引脚映射**仍来自 **B 级固件样本证据**；控制器精确型号、排线和电气极性尚未经实机核对。资料：[guanzi008 原厂显示链路重放](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/display.md)、[qshosfw K10 引脚表](https://github.com/qshosfw/kern/blob/main/src/board/uv-k1/src/pins/k10_pro.rs)。

可查证的键盘事实：渠道资料称正面 **19 键**，另有侧面功能键与 PTT；K10 原厂固件研究的矩阵线为 **4 条扫描输出 × 5 条输入**，并记录 **PC13 独立 PTT**。但外壳键帽的完整主/副标、扫描编号与物理排布顺序仍需 K10 Pro 实物图核对，不能挪用 K6 的 4×4 键位表。

## 6. MCU 端口与互连：公开第三方可追溯映射

下表专门记录 **K10 Pro 原厂固件研究和 K10 专用板级文件**中出现的 MCU 端口名称；不是 LCD 排线/芯片封装的物理脚号，也**不是本机 PCB 连通性实测**。

| 功能 | MCU 端口 / 总线 | 依据与限制 |
| --- | --- | --- |
| 主 RF 三线控制 | **PF5 SCK / PF6 双向 DATA / PF9 CS#** | 原厂固件 MMIO 重放与 K10 板级实现相符 |
| 广播芯片控制 | **PB8 SCL / PB9 SDA**，I²C1 | SI4732 分支可见地址 **0x11**；BK1080 同总线的地址 **0x40** 来自第三方板级声明，待实机 I²C ACK |
| SPI NOR | **PA0 SCK / PA1 MOSI / PA2 MISO / PA3 CS#**，SPI2 | 固件映射 + 25Q32 容量线索；JEDEC 未实测 |
| LCD SPI | **PA5 SCK / PA7 MOSI**，SPI1 | 原厂指令路径为单色数据流 |
| LCD CS# / D-C | **PB2 / PF2** | 控制器精确型号及 FPC 排线针序未确认 |
| 背光 PWM | **PB6 红 / PA15 绿 / PB5 蓝** | 原厂外设配置支持三路 PWM；驱动晶体管极性待测 |
| 键盘矩阵输出 | **PF8 / PB4 / PB3 / PA14** | PA14 与 SWCLK 复用，调试时需要注意 |
| 键盘矩阵输入 | **PB15 / PB14 / PB13 / PB12 / PA8** | 扫描矩阵 4×5，具体键帽映射待实机核对 |
| PTT | **PC13**（低有效） | 来自 K10 专用 BSP |
| 旋钮电源状态 | **PB7** | 第三方 K10 BSP 提供的电源感知引脚；硬件上是否所有批次同样连接待核对 |
| 音频 PA 使能 | **PA6** | 功放型号/极性需实机核对 |
| 模拟输入 | **PB0 电池测量 / PB1 APRS/音频采样** | 来自原厂 ADC 初始化路径和第三方 K10 BSP；真实模拟前端元件未确认 |
| 蓝牙通信候选 | **USART3：PB10 / PB11** | qshosfw K10 专用工程注释，待独立实测 |
| GNSS/侧面 K 口复用候选 | **USART1：PA9 / PA10** | qshosfw 原理图声明，复用开关及实际波特率待测 |
| 键盘照明 | **PA13** | 第三方 K10 引脚表说明与 SWDIO 复用，待物理验证 |

参考：[guanzi008 pinmap](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/pinmap.md)、[guanzi008 display](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/display.md)、[qshosfw K10 pins](https://github.com/qshosfw/kern/blob/main/src/board/uv-k1/src/pins/k10_pro.rs)、[qshosfw K10 BSP](https://github.com/qshosfw/kern/blob/main/src/board/uv-k10pro/src/lib.rs)。

**原理图证据说明**：qshosfw 的源码注释称已与 `UVK10PRO_SCH.pdf`、原厂固件 `K10PRO_ENG_v8.02.16_publish.bin` 核对。本次没有独立成功取得并逐页审阅该 PDF，因此本表按“第三方声明/原厂固件研究”记录，不能写成“本文已核对原理图全部网络”。

## 7. 固件启动、数据通道和校准保护（硬件边界，不是刷机教程）

[IJV V6 官方说明](https://ijvradio.com/manual/v6/en/inizio.html)明确把 UV-K10 与 UV-K10 Pro 列为支持目标，使用**机身 USB-C 数据线**连接 RadioManager。它描述的 K10 操作是关机、按住 PTT 开机进入 Boot 模式；**V6 不使用侧面 K 型写频线进行烧录**。这证实有实际固件在走 USB-C 路径，但**不证明所有 Bootloader 的 USB 握手协议都相同**。

同一说明明确警告：

- 首次安装前应从**原厂固件环境**读取并保留原机校准值，尤其影响末级 PA 的校准；不能把另一台机的默认值视为等价替代；
- K10/K10 Pro 刷机完成后有**重新开机、再次连接、恢复校准/模块**的步骤；
- 完整固件刷入可能清除频道、设置及模块数据；应区别固件区、可变用户数据区、出厂校准与模块数据；
- **不要仅因为 MCU 同属 PY32F071 就套用 UV-K1 镜像或刷机工具的地址和协议**。

以上是公开产品/固件行为事实与安全边界。本文不包含任何未经 K10 Pro 校验的写入命令、烧录地址或固件二进制。

## 8. 待核验清单（作为独立硬件记录）

| 优先级 | 需要的直接证据 | 能解决的问题 |
| --- | --- | --- |
| P0 | 本台机身/电池/SKU、出厂固件与 Bootloader 字符串、设备上报型号 | 确定 Basic/GPS/Full 与硬件修订，避免误把销售名称当作 BOM |
| P0 | 主板正反面清晰照片、PCB Revision、MCU/RF/NOR/音频/蓝牙/GNSS 的完整丝印 | 确认 PY32F071C1、BK4829、25Q32、BK1080、SI4732 等到底哪些确实同板 |
| P0 | 只读备份、JEDEC/SFDP、存储镜像范围及工厂校准独立备份 | 确认 4 MiB、读写边界、校准/Bootloader 保护 |
| P0 | USB-C Boot 模式枚举、VID/PID、接口描述符及协议抓取（先只读） | 区分原生 USB、桥接、烧录/运行模式 |
| P1 | 屏幕模组/排线丝印、测试图与背光 PWM 波形 | **单色屏 + 彩色背光已获机主确认**；仍需核实 128×64 分辨率、控制器型号、三路 PWM 电气特性、方向与连接 |
| P1 | I²C 扫描与 SI4732/BK1080 上电、音频选择实测 | 确认广播器件的实际装配和独立音频路径 |
| P1 | GNSS 模组原始 NMEA、PPS、蓝牙 GATT/串口抓包 | 确认 ATGM336H 后缀、定位/蓝牙芯片及串口复用关系 |
| P1 | 示波器/频谱仪、50 Ω 假负载下的各档位 TX、接收灵敏度、底噪与温升 | 验证 10 W/各频段功率、杂散及 RF 性能，避免仅凭商家数字下结论 |
| P2 | 键盘/侧键开关矩阵、ADC 电池分压、音频功放及模拟开关通断记录 | 确认可复现的电气引脚、有效电平与软件矩阵 |

## 9. 参考资料与来源限制

1. **厂商入口**：[泉盛 UV-K10 Pro 产品页](https://qsfj.com/products/11145)；[泉盛写频 App 政策（明确 K10 Pro 使用 K8 机型协议）](https://qsfj.com/privacy-policy.html)。
2. **厂商规格二次整理**：[Ham Imports（版本、规格、RF 功率和专用 HF 天线）](https://hamimports.com/radio/quansheng-uv-k10-pro/)、[RigReference（技术数据）](https://rigreference.com/rigs/6854-quansheng-uv-k10-pro)、[SHJ 渠道规格](https://tiengu.com/product/quansheng-uv-k10-pro-single-radio/)。销售规格不是 PCB 拆解证明。
3. **第三方固件作者**：[IJV Firmware V6 安装和版型](https://ijvradio.com/manual/v6/en/inizio.html)、[模块/USB BT 说明](https://ijvradio.com/manual/v6/en/moduli.html)。是**该固件实际支持路径**的第一手说明，但不含 K10 全量原理图或可公开使用的源代码。
4. **原厂 K10 Pro 固件逆向**：[guanzi008/uv-k10pro-firmware：hardware-research](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/hardware-research.md)、[pinmap](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/pinmap.md)、[display](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/display.md)、[GNSS](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/gnss-hardware.md)、[Bluetooth](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/bluetooth-hardware.md)。研究者报告的部分器件名称来自其机主，固件仿真只能验证软件端口活动。
5. **另一 K10 专属板级参考**：[qshosfw/kern 的 K10 引脚表](https://github.com/qshosfw/kern/blob/main/src/board/uv-k1/src/pins/k10_pro.rs)、[BSP](https://github.com/qshosfw/kern/blob/main/src/board/uv-k10pro/src/lib.rs)、[蓝牙链路](https://github.com/qshosfw/kern/blob/main/src/board/uv-k10pro/src/ble.rs)。代码注释声称核对过 `UVK10PRO_SCH.pdf`，**本文尚未独立复核该图纸**。
6. **其他公开资料**：[guanzi008 K10 Web 硬件和协议报告](https://github.com/guanzi008/uv-k10pro-web/blob/main/docs/hardware-profile.md)、[Brico-Hams 早期硬件调查](https://github.com/Brico-Hams/Radio-Web-install/blob/main/docs/UV-K10-PRO-VIABILIDAD.md)。早期报告中的“没有已知 MCU/开发项目”属于**当时的检索状态**，不能凌驾于后来出现的 K10 专属逆向和板级文件。

**维护原则**：只在拿到更强的 K10 Pro 专属证据后提升结论等级。新批次新板号应记录独立差异；不把 K5/K6/K1 的旧引脚、镜像格式或校准区照搬。该文件是**硬件事实与证据索引**，不意味着任何现有固件已实现 K10 Pro 支持。
