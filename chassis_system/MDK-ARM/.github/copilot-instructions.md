# AI 助手使用说明（仓库专用）

目的：帮助 AI 编码助手快速理解此 STM32 底盘固件工程的关键架构、开发流程和常见修改点，便于安全、可复现地实现小范围改动。

主要架构要点
- **控制回路**：遥控输入（DBUS）通过串口 DMA 接收并在 `DBUS_receivedata` 解析（[DBUS.c](DBUS.c#L1-L40)），在 UART 回调中触发 `chassis_resolve()`（[usart_work.c](usart_work.c#L1-L40)）。
- **运动学 → 目标速度**：`chassis_resolve()`（[chassis.c](chassis.c#L1-L40)）把遥控量转换为四轮目标速度，结果写入 `motor_control[].speed`。
- **闭环控制**：定时器中断（TIM2）在 `HAL_TIM_PeriodElapsedCallback`（[tim_work.c](tim_work.c#L1-L60)）中读取电机反馈 `motor[].speed`，调用 `PID_Compute`（[pid_work.c](pid_work.c#L1-L80)）生成输出并通过 CAN 发送（`CAN_send`，[can_work.c](can_work.c#L1-L120)）。
- **CAN 通信约定**：
  - 电机上报 ID 范围：0x201..0x204（接收时减去 0x201 形成索引，见 `CAN_receive`，[can_work.c](../can_work.c)）。
  - 主控发送汇总命令使用 0x200（见 `CAN_send`）。

关键文件（快速参考）
- `[DBUS.c](DBUS.c#L1)`：遥控数据解析与离线处理。
- `[usart_work.c](../usart_work.c)`：UART DMA 回调入口，触发 DBUS 解析和运动学计算。
- `[chassis.c](chassis.c#L1)`：底盘正运动学与 `motor_control` 目标计算。
- `[tim_work.c](../tim_work.c)`：定时器回调负责调用 PID、检测 DBUS 离线并发送 CAN 输出。
- `[pid_work.c](../pid_work.c#L1)`：PID 实现与初始化参数位置。
- `[can_work.c](can_work.c#L1)`：CAN 过滤、发送与接收解包逻辑。
- `[vofa_work.c](vofa_work.c#L1)`：可选 telem（VOFA）通过 UART1 DMA 发送浮点数组。

构建 / 烧录 / 调试
- 项目基于 Keil MDK uVision（存在 `.uvprojx` / `.uvoptx`），工作区提供 VS Code 任务用于触发 eide 构建与烧录：

```bash
# 在 VS Code 命令面板或任务面板运行：
# Run task "build" —— 触发构建
# Run task "flash" —— 烧写到设备
# Run task "build and flash" —— 一键构建并烧写
# Run task "rebuild" / "clean" —— 重建 / 清理
```

- 构建产物位于 `build/` 与 `chassis_system/` 下（.axf / .d 文件等），不要在 AI 自动更改中直接编辑这些生成文件。
- 调试配置位于 `DebugConfig/`（Keil debug conf）。

工程约定与风格（可被 AI 依赖的规则）
- 优先保持 HAL 回调使用方式（`HAL_UART_RxCpltCallback`、`HAL_TIM_PeriodElapsedCallback`、`HAL_CAN_RxFifo0MsgPendingCallback`）。
- 所有外设回调在各自 `*_work.c` 文件中处理（例如 `usart_work.c`、`tim_work.c`、`can_work.c`）。新增回调或修改回调逻辑时，请仅在对应 `*_work.c` 中改动。
- CAN 数据的打包/解包以 2 字节为一组（高字节在前），示例见 `CAN_send` 与 `CAN_receive`（[can_work.c](can_work.c)）。
- PID 参数集中在 `pid_work.c` 的 `PIDinit_ALL()` 中，可直接调整测试（注意硬件风险）。
- DBUS 数据长度/偏移为 18 字节（`HAL_UART_Receive_DMA(..., 18)`）且解析采用位操作，修改时务必保持解析位移一致（见 [DBUS.c](../DBUS.c#L1-L40)）。

建议的 AI 操作模式
- 做小而局部的更改：修改单个模块（例如仅调整 PID 常量）并在提交说明中注明测试步骤。
- 变更外设/回调行为前，先在对应文件中定位入口（如 `HAL_TIM_PeriodElapsedCallback`、`HAL_UART_RxCpltCallback`、`HAL_CAN_RxFifo0MsgPendingCallback`）。
- 在引入新公用变量或结构时，优先添加到对应头文件（例如 `can_work.h`、`chassis.h`、`pid_work.h`），并保持现有命名风格。
- 避免改动 `.uvprojx`、生成目录（`build/`、`chassis_system/`）以及工具链配置，除非用户明确要求。

需要人工确认的高风险变更
- 改动 PID 算法、CAN ID 或电机比例因子（`R`、`car_r`、齿比常数），这些直接影响硬件行为，AI 在修改前必须提醒并请求确认。

如果有遗漏或特殊用例请指出（例如自定义 bootloader、外部测控接口或额外硬件），我会补充入本文件。

-- 仓库自动生成，若需对内容合并/修正请回复说明想要补充的部分。
