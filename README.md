# LVGL 车机中控 PC 模拟器

这是一个基于 LVGL 实现汽车中控系统的 PC 端模拟器项目。项目使用 SDL2 在电脑窗口中运行 LVGL 界面，便于在没有嵌入式硬件的情况下开发、调试和展示车机 UI。

当前默认启动的是一个 `320x240` 分辨率的车机中控界面，入口位于 `src/main.c`，主界面由 `src/car_center` 模块创建。

## 功能概览

- 使用 SDL2 创建 PC 窗口并接入鼠标、滚轮、键盘输入。
- 使用 LVGL 绘制车机中控界面。
- 当前默认界面包含顶部状态、导航区域、车辆信息、快捷控制等内容。
- 项目保留了多个 UI 模块，方便对比、复用或继续迭代。
- 可选集成 FreeRTOS，用于更接近嵌入式系统的任务调度模拟。

## 目录结构

```text
.
├── CMakeLists.txt              # CMake 构建入口
├── lv_conf.h                   # LVGL 主配置文件
├── manifest.json               # LVGL 项目元信息
├── simulator.code-workspace    # VSCode 工作区配置
├── src
│   ├── main.c                  # 默认非 FreeRTOS 程序入口
│   ├── hal                     # SDL 显示与输入适配
│   ├── car_center              # 当前默认车机中控 UI
│   ├── ui                      # 备用/历史车机 UI 模块
│   ├── AI                      # 备用简化车机 UI 模块
│   ├── freertos_main.c         # FreeRTOS 模式入口示例
│   └── freertos                # FreeRTOS POSIX 端口相关代码
├── lvgl                        # LVGL 源码、示例和 demos
├── SDL2-2.32.10                # 本地 SDL2 包
├── FreeRTOS                    # FreeRTOS Kernel
└── config
    └── FreeRTOSConfig.h        # FreeRTOS 配置
```

## 环境要求

需要准备以下工具：

- CMake
- Ninja 或 Make
- MinGW GCC / G++ 或其他 C/C++ 编译器
- SDL2

当前本地工程已经带有 `SDL2-2.32.10`、`lvgl` 和 `FreeRTOS` 目录。Windows 下可配合仓库外层的本地 CMake / MinGW 工具链使用。

## 构建与运行

在项目根目录执行：

```powershell
cmake -B build
cmake --build build
```

构建完成后，可直接运行：

```powershell
.\bin\main.exe
```

也可以使用 CMake 中定义的 `run` 目标：

```powershell
cmake --build build --target run
```

默认构建产物输出到 `bin` 目录。

## 当前运行入口

默认入口文件是 `src/main.c`。当前主要流程如下：

1. 调用 `lv_init()` 初始化 LVGL。
2. 调用 `sdl_hal_init(320, 240)` 创建 SDL 窗口和输入设备。
3. 清理当前活动屏幕。
4. 调用 `car_center_ui_create(lv_screen_active())` 创建车机中控主界面。
5. 在循环中调用 `lv_timer_handler()` 驱动 LVGL 刷新和事件处理。

如果要切换到其他 demo 或 UI，请先检查 `src/main.c` 当前调用的初始化函数。

## 主要模块说明

### `src/hal`

负责 SDL HAL 初始化，包括：

- 创建 SDL 窗口。
- 绑定鼠标、鼠标滚轮和键盘输入。
- 设置鼠标光标图片。
- 设置 LVGL 默认显示和输入 group。

### `src/car_center`

当前默认主界面模块。对外接口是：

```c
lv_obj_t * car_center_ui_create(lv_obj_t * parent);
```

该模块面向 `320x240` 紧凑屏幕设计，适合作为车机中控页面的基础。

### `src/ui` 和 `src/AI`

这两个目录中保留了已有的车机 UI 实现，包含状态栏、应用页、音乐、空调、灯光、CAN、电池、环境等页面或简化页面示例。它们当前仍会被 CMake 编译，但默认入口没有启动这些界面。

## 当前 LVGL 配置

`lv_conf.h` 中当前关键配置包括：

- `LV_COLOR_DEPTH 32`
- `LV_USE_OS LV_OS_NONE`
- `LV_USE_PERF_MONITOR 0`

项目当前默认不启用 FreeRTOS，使用普通循环调用 `lv_timer_handler()`。

## 启用 FreeRTOS

如果需要使用 FreeRTOS，需要同时修改 CMake 选项和 LVGL 配置。

配置 CMake：

```powershell
cmake -B build -DUSE_FREERTOS=ON
```

并在 `lv_conf.h` 中将：

```c
#define LV_USE_OS   LV_OS_NONE
```

改为：

```c
#define LV_USE_OS   LV_OS_FREERTOS
```

FreeRTOS 配置文件位于 `config/FreeRTOSConfig.h`。当前 heap 设置较大，用于保证 SDL 窗口调试时有足够内存。

## 开发提示

- 新增 `.c` 源文件后，通常需要同步加入 `CMakeLists.txt`。
- 修改默认启动界面时，优先查看 `src/main.c`。
- 修改显示尺寸时，需要同时关注 `sdl_hal_init(width, height)` 和具体 UI 模块的布局尺寸。
- `build/` 和 `bin/` 是构建产物目录，不建议提交。
- `lvgl`、`SDL2-2.32.10`、`FreeRTOS` 是项目依赖目录，除非明确需要升级或适配，不建议大范围修改。

## 许可证

原始 LVGL PC 模拟器项目和相关依赖保留各自许可证。项目根目录中包含 `licence.txt`，第三方依赖目录中也包含对应许可证文件。
