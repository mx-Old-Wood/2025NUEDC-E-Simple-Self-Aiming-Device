# 第三方声明

本仓库包含项目代码、供应商 SDK 快照、开源支持库、预编译库以及生成的机器学习模型。以下内容依据本地文件中的证据整理，仅用于说明发布边界；它们不替代原始许可证文本，也不构成法律意见。

## SEEKFREE MSPM0G3507 开源库

- 上游参考：https://gitee.com/seekfree/MSPM0G3507_Library.git
- 本地范围：`M0 Code/2025_E/libraries/` 以及 `M0 Code/2025_E/project/` 下由 SEEKFREE 衍生的工程框架。
- 版本依据：`libraries/doc/version.txt` 记录为 `V1.0.0`；源码头部记录首次版本日期为 2025-06-01，开发环境为 Keil MDK 5.37。
- 版权声明：Copyright (c) 2022 SEEKFREE / Chengdu Seekfree Technology Co., Ltd.
- 许可证依据：源码头部声明 GNU GPL version 3 or any later version，并要求保留 SEEKFREE 版权声明。
- 缺失材料：源码头部引用了 `libraries/doc/GPL3_permission_statement.txt` 和 `libraries/LICENSE`，但当前快照中均不存在；本地未保留确切提交记录。
- 二进制依赖：Keil 工程引用了 `libraries/zf_device/zf_device_config.lib`，其旁未找到单独的二进制再发布条款。

## SEEKFREE TC264 开源库

- 上游参考：https://gitee.com/seekfree/TC264_Library.git
- 本地范围：`TC264 Code/2025E/libraries/zf_*` 以及 `TC264 Code/2025E/user/` 下由 SEEKFREE 衍生的工程框架。
- 版本依据：`libraries/doc/version.txt` 记录为 `V3.4.0`；源码头部记录开发环境为 AURIX Development Studio 1.10.2，目标为 TC264D。
- 版权声明：Copyright (c) 2022 SEEKFREE / Chengdu Seekfree Technology Co., Ltd.
- 许可证依据：源码头部和 `libraries/doc/GPL3_permission_statement.txt` 声明 GNU GPL version 3 or any later version。
- 缺失材料：源码头部引用了 `libraries/LICENSE`，但当前快照中不存在；本地未保留确切提交记录。
- 二进制依赖：仓库保留了 `libraries/zf_device/zf_device_config.a`，其旁未找到单独的二进制再发布条款。

## Texas Instruments MSPM0 SDK 组件

- 本地范围：`M0 Code/2025_E/libraries/sdk/ti/` 和 `M0 Code/2025_E/libraries/sdk/ti_config/`。
- 版权声明：DriverLib 和器件支持文件分别包含 Texas Instruments 版权声明。
- 许可证依据：检查到的 DriverLib 文件头部包含 BSD 风格的再发布条件、免责声明和保证免责条款。
- 版本依据：保留的本地元数据中未找到确切的 MSPM0 SDK 发布版本号。
- 发布边界：未使用的预编译 DriverLib 目录已从 Git 发布中排除；Keil 清单直接编译对应的 DriverLib 源码。

## Arm CMSIS Core

- 本地范围：`M0 Code/2025_E/libraries/sdk/third_party/CMSIS/Core/`。
- 版本依据：`cmsis_version.h` 记录 CMSIS Core(M) 5.4。
- 版权与许可证依据：各头文件包含 Arm 版权声明和 Apache-2.0 许可声明。
- 发布边界：Keil 工程未引用 CMSIS-DSP 目录，因此该目录已从 Git 发布中排除。

## Infineon iLLD

- 本地范围：`TC264 Code/2025E/libraries/infineon_libraries/`。
- 版本依据：`IfxLldVersion.h` 记录 generation 1、major 0、major update 1、minor 11、revision 0；文件中标识为 `iLLD_1_0_1_11_0`。
- 版权声明：Copyright (c) 2019 Infineon Technologies AG.
- 许可证依据：检查到的头文件包含 Boost Software License 1.0 的备用条款，并要求随源代码分发保留版权和许可证声明。

## Maix 运行时与生成的模型资产

- 本地范围：`MaixCam Code/2025E/`。
- `main.py` 依赖 MaixPy 运行时，但本仓库未包含 MaixPy 运行时源码。
- `app.yaml` 将应用标记为 MaixHub 生成，版本为 1.0.0。
- 主模型 `model_3356.mud` 按项目所有者说明存储在 MaixCam 内部，本仓库有意不公开；`main.py` 通过 `/root/models/model_3356.mud` 调用它。
- `model_230613.mud`、`model_230613.cvimodel` 和 `report.json` 是 `app.yaml` 列出的公开备用模型资产，描述一个包含 `biaoba` 类别的 YOLOv5 检测器。
- 公开模型资产旁未发现许可证或模型再发布授权。项目所有者仍需确认备用模型、报告、图标和底层训练材料的发布权利。

## 发布状态

当前尚未选择根项目许可证。今后添加根许可证时，不应将第三方文件误认为已被重新授权；它们仍受各自的版权声明和许可证约束。公开发布前需要完成以下事项：

1. 找回并纳入两个 SEEKFREE 快照引用的完整许可证文件。
2. 确认两个 `zf_device_config` 预编译库的再发布条款。
3. 确认公开 MaixHub 备用模型资产和训练报告的发布权利；主模型仍按设计保留在公开目录之外。
4. 为项目自有代码选择与 GPL-3.0-or-later 组件兼容的许可证。

本地工作区还包含由 `.gitignore` 有意排除的内容：未被引用的 RT1064DVL6A SEEKFREE 组件副本、未使用的 CMSIS-DSP 和 MCUboot 快照（包括测试密钥文件）、未使用的 TI 预编译 DriverLib 压缩库，以及 MaixCam `dist/` 打包目录。这些文件仍保留在本机，但不属于拟发布的 Git 树。
