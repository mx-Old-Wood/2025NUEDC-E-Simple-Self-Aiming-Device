# 2025 年全国大学生电子设计竞赛 E 题：简易自行瞄准装置

本仓库保存一套面向 2025 年全国大学生电子设计竞赛 E 题的固件工程快照。已提交的核心链路由 MaixCam 完成靶纸检测和中心坐标计算，TC264D 根据视觉结果驱动双轴步进机构并控制激光；仓库还包含一套基于 MSPM0G3507 的光电循迹移动底盘程序。

## 实物照片

以下照片展示当前装置的实物外观，包括摄像头、双轴执行机构、控制板和移动底盘；照片仅作结构参考，不代表仓库已经完成实机验收。

![装置实物与控制板](docs/images/简易自行瞄准装置实物图1.jpg)
_图 1：装置实物与控制板。_

![装置侧面与双轴机构](docs/images/简易自行瞄准装置实物图2.jpg)
_图 2：装置侧面，可见摄像头、双轴机构与移动底盘。_

## 系统组成

```mermaid
flowchart LR
    Target[靶纸] --> Camera[MaixCam 摄像头]
    Camera --> Vision[YOLOv5 检测 + 轮廓提取 + 透视校正]
    Vision -- "UART 115200 / 7 字节帧" --> Aim[TC264D 瞄准控制]
    Aim --> Gimbal[双轴步进机构]
    Aim --> Laser[激光输出]

    Track[10 路光电传感器] --> Base[MSPM0G3507 移动底盘]
    Encoder[左右编码器] --> Base
    Base --> Motors[左右驱动电机]
    Base -. "4 字节里程帧；接收端未随仓库提供" .-> External[外部设备]
```

### MaixCam 视觉端

- 入口：[MaixCam Code/2025E/main.py](MaixCam%20Code/2025E/main.py)
- 使用 MaixPy 的 `camera`、`display`、`image`、`nn`、`pinmap` 和 `uart` 接口。
- 在 448 x 448 图像上运行 YOLOv5，选取面积最大的检测框，再通过自适应二值化、最大轮廓和四点透视变换估计靶纸中心。
- 通过 `/dev/ttyS1`（A18/A19，115200 bit/s）持续发送 7 字节二进制帧。
- 随仓库保存的 `model_230613.mud` 与 `model_230613.cvimodel` 是备用 YOLOv5 模型，输入为 448 x 448、单类别为 `biaoba`，其中 `.cvimodel` 大小约 7.14 MiB，不需要 Git LFS。主模型存储在 MaixCam 内部，不随仓库暴露。

视觉帧格式如下，坐标和尺寸在发送前除以 2，以适配单字节字段：

| 偏移 | 内容                                   |
| ---- | -------------------------------------- |
| 0    | 帧头 `0xA3`                            |
| 1    | 中心 X / 2                             |
| 2    | 中心 Y / 2                             |
| 3    | 检测框半宽，即原图宽度 / 2             |
| 4    | 检测框半高，即原图高度 / 2             |
| 5    | 检测状态：`1` 为检测到，`0` 为未检测到 |
| 6    | 帧尾 `0xB3`                            |

### TC264D 瞄准端

- 入口：[TC264 Code/2025E/user/cpu0_main.c](TC264%20Code/2025E/user/cpu0_main.c)
- MaixCam 接收与帧解析：[maxicam_uart.c](TC264%20Code/2025E/code/maxicam_uart.c)
- 双轴 PID、距离估计和激光逻辑：[Drawing.c](TC264%20Code/2025E/code/Drawing.c)
- 步进脉冲与方向控制：[Stepping.c](TC264%20Code/2025E/code/Stepping.c)
- UART3 使用 P15.6/P15.7，波特率为 115200 bit/s；图像目标点设为 `(224, 224)`。
- 按键置位启动标志后，CCU61 通道 1 的周期中断运行图像 PID 并更新两轴 PWM 脉冲计数。
- 检测状态有效且两个方向误差绝对值均不大于 2 时，程序将 P20.6 激光输出置高。

### MSPM0G3507 移动底盘

- 入口：[M0 Code/2025_E/project/user/src/main.c](M0%20Code/2025_E/project/user/src/main.c)
- 每 50 ms 读取左右编码器和 10 路光电传感器，计算循迹偏差，并通过增量式 PID 更新左右电机 PWM。
- IPS200 用于菜单和运行数据显示；默认停车，按键操作后解除 `stop_flag`。
- UART2 使用 B17/B16，持续发送 `[0xA3, 距离整数部分, 距离小数后两位, 0xB3]`。
- 当前 TC264D 与 MaixCam 源码中均未找到该 4 字节帧的对应接收器，因此移动底盘与瞄准端之间的集成方式尚未被仓库完整记录。

## 仓库结构

```text
.
├── MaixCam Code/2025E/   # MaixPy 应用、模型描述、模型二进制和训练报告
├── M0 Code/2025_E/       # MSPM0G3507 Keil 工程、逐飞库与 TI SDK 子集
├── TC264 Code/2025E/     # TC264D AURIX Development Studio 工程与逐飞库
├── docs/images/           # 项目实物照片
├── README.md
└── THIRD_PARTY_NOTICES.md
```

三个原始工程目录保持原位，以保留 IDE 清单中的相对路径。构建输出、打包产物和个人 IDE 状态由 `.gitignore` 排除，但不会从本地工作区删除。

## 构建与部署

### MaixCam

1. 使用与 `maix` Python API 兼容的 MaixPy/MaixVision 环境打开 `MaixCam Code/2025E`。
2. 部署时确保 MaixCam 内部已存储主模型 `/root/models/model_3356.mud`；该路径是当前固件约定的调用接口，主模型二进制不随仓库发布。
3. 备用模型已暴露为 `model_230613.mud` 与 `model_230613.cvimodel`，并由 `app.yaml` 列入应用包；需要使用备用模型时按该清单部署。`dist/` 是可重复生成的发布目录，不纳入源码提交。

### MSPM0G3507 / Keil MDK

1. 安装 Keil MDK 5.37 或兼容版本，以及 MSPM0G3507 所需的器件支持包。
2. 打开 [SeekFree_MSPM0G3507_Device_Library.uvprojx](M0%20Code/2025_E/project/keil/SeekFree_MSPM0G3507_Device_Library.uvprojx)。
3. 选择 `SeekFree_MSPM0G3507_Device_Library` 目标并执行 Rebuild。
4. 工程配置生成 HEX 文件；`Objects/`、`Listings/`、HEX、AXF 和映射文件不纳入源码提交。

### TC264D / AURIX Development Studio

1. 安装 AURIX Development Studio 1.10.16 或兼容版本，并确保 TASKING VX-toolset 已可用。
2. 将 `TC264 Code/2025E` 作为 Existing Project 导入工作区。
3. 选择 TASKING 的 `Debug`/`Release` 配置，或在本机正确配置 TriCore GCC 后使用 External GCC 配置。
4. 使用 `Lcf_Tasking_Tricore_Tc.lsl` 链接脚本执行 Clean Build。

本次本机验证记录：Keil MDK uVision 5.41 / ArmClang 6.22 对 MSPM0 工程 Rebuild 成功（0 errors, 0 warnings）；AURIX Development Studio 1.10.16 集成的 TASKING VX-toolset 1.1r8 对 TC264D Debug 配置 Clean Build 成功（0 errors, 4 warnings，其中包含 `code/Drawing.c:173` 的未使用变量）。构建验证在隔离副本中完成，未进行烧录、上电或实机测试。

## 已知限制与安全注意事项

- MaixCam 主模型存储在设备内部且不随仓库发布；仓库中的 `model_230613` 仅作为备用模型。公开仓库不能单独复现主模型推理，仍需使用已配置主模型的设备或按 `app.yaml` 部署备用模型进行验证。
- TC264D 的 `recieve_arry` 当前声明为 6 字节，但解析的是 7 字节帧，帧尾写入存在越界风险；修复并重新编译验证后再连接执行机构。
- 激光控制路径只找到置高操作，没有找到对应的自动关闭路径。调试时应先断开激光供电，使用低风险指示源完成运动和协议验证，并提供独立的硬件急停/断电手段。
- PID、焦距、靶纸尺寸、光电权重和电机方向均包含现场标定常量，移植到不同机械结构后必须重新标定。
- 仓库没有自动化测试、硬件接线文档、训练数据集、标定记录或实机验收数据。
- 源文件同时包含 UTF-8 和 GBK 编码。仓库不做批量转码；修改前应在对应 IDE 中确认文件编码，避免损坏中文注释或字符串。

## 许可与第三方代码

逐飞 MSPM0G3507/TC264 开源库、TI MSPM0 SDK 子集、CMSIS Core、Infineon iLLD、预编译设备库以及 MaixHub 生成的模型资产具有不同的权利边界，详见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。

当前仓库没有根 `LICENSE`，且两个逐飞库快照都缺少源码头部所引用的完整 `libraries/LICENSE` 文件。公开推送前需要由项目权利人选择与 GPL-3.0-or-later 依赖兼容的项目许可证、补齐上游许可文本，并确认模型及训练报告允许再发布；在此之前，不应把仓库描述为已完成许可清理的开源发布。
