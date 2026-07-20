# MicroTaskOS

蓝桥杯「单片机开发与应用」竞赛用任务调度器模板（2025 年参赛期间整理，2026-07 归档）。

基于定时器时间片轮询的协作式调度框架，在 CT107D 竞赛板上替代阻塞式 delay：把数码管扫描、按键检测、LED 等拆成互不阻塞的周期任务，全部跑在一个主循环里。

## 开发环境

- IDE / 工具链：Keil uVision（C51）
- 目标芯片：STC15F2K60S2 @ 12 MHz（CT107D 蓝桥杯竞赛板）
- 烧录：STC-ISP，固件为 `prj.hex`

## 目录结构

| 路径 | 说明 |
|---|---|
| `main.c` | 调度器核心 + 数码管 / 矩阵键盘 / LED 演示任务 |
| `STARTUP.A51` | 标准 8051 启动文件 |
| `drivers/` | 蓝桥杯官方外设驱动源码（iic / onewire / ds1302）。已加入 include 路径，默认**未参与编译**，需要时在 Keil 里把对应 `.c` 添加进 Source Group |
| `prj.uvproj` / `prj.uvopt` | Keil 工程文件 |
| `prj.hex` | 归档时最后一次构建的固件快照（重新编译的输出在 `Objects/`，已被 git 忽略） |
| `keilkill.bat` | Keil 中间文件清理脚本（按扩展名递归删除） |

## 调度器原理

- 定时器 1 以 100 µs 周期中断（`Timer1Init` / `t1_int`）：每次中断把 `task_time[]` 中非零项减 1，减到 0 时清除对应任务的挂起标志 `task_this[]`。
- 任务在主循环中轮询自己的标志，用 `os_delay(t)`（单位 ms）登记下次唤醒时间后立即返回，不阻塞。
- 主循环每圈无条件执行数码管动态扫描 `smg_flash()`、LED 输出和页面渲染 `page_flash()`；示例中任务 1~8 为 100~800 ms 的 LED 翻转，任务 9 为矩阵键盘扫描 + 按下/抬起边沿检测。
- 最大任务数由 `max_task` 控制（默认 10）。

新增一个周期任务的最小写法（在主循环内）：

```c
task_now = 5;              /* 选一个未用的任务号（< max_task） */
if(!task_this[task_now])
{
    /* 任务体 */
    os_delay(50);          /* 50 ms 后再次进入 */
}
```

## 注意事项

- **编码**：`main.c`、`keilkill.bat` 为 GBK（Keil 在中文 Windows 下的默认编码），在 GitHub 网页等 UTF-8 环境下中文注释显示乱码属正常现象，保持原样即可（转成 UTF-8 后 Keil 打开反而乱码）；`drivers/` 下官方驱动为 UTF-8。仓库已通过 `.gitattributes` 禁用 git 的行尾/编码转换，保证字节级原样。
- `os_delay()` 对 `task_time` / `task_this` 的写入与定时器 1 中断之间存在理论竞态，竞赛场景未做临界区保护。
- 工程内记录的 StartupFile 路径为 `LIB\STARTUP.A51`，实际文件在根目录，编译以 Source Group 中的 `.\STARTUP.A51` 为准。
- `prj.uvproj` 的仿真时钟为 35 MHz，实际板载主频以 `Timer1Init` 注释（12 MHz）为准。
- 驱动目录原名 `obj`，归档时更名为 `drivers`（同步修改了 `prj.uvproj` 的 include 路径）。
