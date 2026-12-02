# UV-K10 Pro：射频总线接线适配（阶段一）

本文件记录 **已经写入仓库的板级映射**，不是硬件实测或可刷写的完整 K10 固件。芯片与证据分级见 [硬件事实](hardware-uvk10-pro.md)。

## 已落实

| 接口 | UV-K1 | UV-K10 Pro（参考原厂固件逆向） |
| --- | --- | --- |
| BK4829 CS# | PF9 | PF9 |
| BK4829 SCK | PB8 | PF5 |
| BK4829 双向 SDATA | PB9 | PF6 |
| BK1080 / SI4732 I²C SCL | PF5 | PB8 |
| BK1080 / SI4732 I²C SDA | PF6 | PB9 |
| LCD SPI1 | PA5 / PA7 | PA5 / PA7 |
| LCD CS# / D-C | PB2 / PA6 | PB2 / PF2 |
| PTT | PB10 | PC13（低有效） |

- BK4829 三线驱动本身仍使用 `GPIO_BK48X9_*` 逻辑线；K10 的 `gpio.c` 将其映射到 PF9/PF5/PF6。
- 将 PY32F071 软件 I²C 实现移入 `drivers/py32f071/i2c.c`，由各板自己的 `i2c-pins.c` 注入物理端口与引脚，避免把 K1 的 PF5/PF6 写死。
- `BK1080` 和 `SI4732` **是接收芯片而非另一颗收发主芯片**；K10 参考资料显示共用 PB8/PB9，但不同销售配置可能只装其中之一或两者；目前不做上电探测或硬件存在性断言。
- K1 的 BK4829/GPIO 映射、I²C 电气配置、BK4829 驱动及已有 K6 支持均保留。

## 明确不在本阶段

- **不建立** `BOARD=uvk10pro` 可构建/可刷写目标；没有 K10 `board.mk`，因为 Bootloader、重启与存储边界尚未形成安全闭环。
- 不初始化 K10 外设，不调用射频发射或 PA GPIO；GPIO 表的未确定信号显式使用 `PY32_GPIO_NONE`。
- 暂不扫描 K10 键盘：现有键盘模型为 4 路输出 × 4 路输入，而 K10 为 4 × 5，且 PA14/PA13 和 SWD 复用。
- 不修改外部 NOR、校准及原厂存储布局；不生成 K10 刷机包。
- LCD RGB 背光 PWM、USB 协议和电源状态 PB7 将单独实现。

## 验证与后续

运行 `python3 tests/uvk10pro-pinmap-regression.py` 检查引脚映射和 K1 隔离；现有 `tests/run.sh` 会运行该检查。K1 的完整编译还需要 CI/交叉工具链验证；K10 上真机验证仍未进行。

后续完成专用的 `board.c`（包括 PB7）、启动链接与恢复机制、只读 NOR 识别、键盘扩展和 RGB 背光，才能将本映射正式接入可运行的 K10 固件。

依据：[`guanzi008/uv-k10pro-firmware` K10 引脚](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/firmware/include/k10/board.h)、[`qshosfw/kern` K10 BSP](https://github.com/qshosfw/kern/blob/master/src/board/uv-k1/src/pins/k10_pro.rs)。
