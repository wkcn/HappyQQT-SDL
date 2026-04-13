# HappyQQT - macOS Port

一个将Intel 8086实模式下编写的NASM+C游戏移植到macOS的现代跨平台版本。

[原始项目](https://github.com/wkcn/HappyQQT-ASM) | [English](#english-version)

## 关于本项目

**HappyQQT**（欢乐QQ堂）是基于腾讯游戏"QQ堂"改编的动作益智游戏。本项目包含两个版本：

- **C+SDL2现代版**（本目录）：跨平台图形化实现，可在macOS、Linux等系统运行
- **8086实模式版**（HappyQQT-ASM目录）：原始的NASM汇编+C实现，配套完整的8086CPU仿真器

## 游戏内容

### 剧情

年兽来到糖果王国踢足球了，你需要打败它！

### 游戏玩法

- **角色操作**：方向键移动，空格踢足球
- **敌方AI**：年兽会主动踢足球还击，智能移动躲避
- **伤害机制**：
  - 被足球击中扣1血
  - 炸弹爆炸造成链式伤害（十字形范围：上下左右）
  - 被击中后获得3秒无敌时间
- **胜利条件**：将年兽血量从5降至0
- **失败条件**：你的血量降至0

### 游戏特性

- 20×12的网格化地图（16像素/格子，总分辨率320×200）
- 4方向×4帧的角色动画
- 自定义VGA 256色调色板
- 60 FPS稳定帧率

## 快速开始

### 前置要求

- macOS 10.13+
- Clang编译器
- SDL2库

```bash
# 使用Homebrew安装SDL2
brew install sdl2
```

### 编译运行

```bash
# 编译
make

# 运行游戏
make run

# 清理编译产物
make clean
```

## 项目结构

### 源代码

```
.
├── main.c         # SDL2初始化、窗口管理、主游戏循环（3个状态：标题/游戏/结束）
├── game.c         # 核心游戏逻辑
│                  # - 玩家和敌手AI运动
│                  # - 足球踢击和炸弹爆炸机制
│                  # - 碰撞检测和伤害系统
│                  # - 能量道具和游戏流程
├── render.c       # 精灵渲染、调色板初始化、资源加载
├── game.h         # 游戏结构体和常量定义
└── render.h       # 渲染接口
```

### 资源文件

游戏素材来自原始项目：

```
HappyQQT-ASM/game/build/   # 编译后的精灵资源
HappyQQT-ASM/game/res/     # 原始ASM格式精灵定义
HappyQQT-ASM/pic/          # 标题屏和游戏截图
```

### 8086实模式版本

```
HappyQQT-ASM/
├── main.cpp              # 仿真器入口点
├── machine.h             # 完整的8086 CPU仿真实现（52KB）
├── memory.h, register.h  # 内存和寄存器管理
├── instruction.h         # 指令定义和解码
├── game/                 # 原始汇编游戏实现
│   ├── source/           # NASM汇编源代码
│   ├── include/          # 公用头文件
│   └── build/            # 编译后的资源
└── Makefile              # 跨平台构建脚本
```

## 源代码统计

- **C代码**：约1,226行（main.c、game.c、render.c、头文件）
- **8086仿真器**：machine.h单文件52KB（完整实现300+条x86指令）
- **总大小**：2.2MB（包括仿真器和图形资源）

## 技术细节

### 渲染系统

- SDL2全屏渲染，使用自定义VGA 256色调色板
- 精灵资源从二进制.res文件加载
- 支持旋转和反射动画

### 游戏状态机

1. **TITLE** - 标题屏（等待空格键开始）
2. **PLAYING** - 游戏进行（玩家操作）
3. **GAMEOVER** - 游戏结束（显示胜负，按空格返回标题）

### 帧时序

- 目标帧率：60 FPS
- 固定时间步：16ms/帧
- 输入处理、游戏逻辑、渲染管线完整分离

## 扩展内容

### 原始8086版本说明

`HappyQQT-ASM/`目录包含了原始的8086实模式版本：

- **纯NASM汇编实现**：kernel.asm、loadknl.asm等
- **自定义8086 CPU仿真器**：用C++编写的完整x86指令集支持
- **多种运行方式**：
  - 原生编译执行
  - QEMU模拟运行
  - Bochs调试器运行

可以通过运行`HappyQQT-ASM/Makefile`来编译运行原始版本。

## 游戏控制

| 按键 | 动作 |
|------|------|
| ↑ | 向上移动 |
| ↓ | 向下移动 |
| ← | 向左移动 |
| → | 向右移动 |
| Space | 踢足球 / 开始游戏 / 返回菜单 |

## 开发信息

- **语言**：C语言（现代版）、NASM汇编（8086版）
- **渲染**：SDL2（现代版）、OpenGL（8086仿真器）
- **跨平台**：macOS、Linux
- **原始项目**：[HappyQQT-ASM](https://github.com/wkcn/HappyQQT-ASM)

## 许可证

游戏素材来自腾讯游戏"QQ堂"，仅供学习交流使用。

---

## English Version

# HappyQQT - macOS Port

A modern cross-platform port of an Intel 8086 real-mode game written in NASM+C to macOS.

[Original Project](https://github.com/wkcn/HappyQQT-ASM)

## About

**HappyQQT** is an action puzzle game adapted from Tencent's "QQ Tang" game. This project contains two versions:

- **C+SDL2 Modern Version** (this directory): Cross-platform graphical implementation for macOS, Linux, etc.
- **8086 Real Mode Version** (HappyQQT-ASM directory): Original NASM assembly+C implementation with a full 8086 CPU emulator

## Gameplay

### Story

The Year Beast came to Candy Kingdom to play football! You need to defeat it!

### Mechanics

- **Controls**: Arrow keys to move, Space to kick football
- **Enemy AI**: Year Beast actively kicks back and moves intelligently
- **Damage System**:
  - Hit by football: -1 HP
  - Bomb explosion: Cross-shaped blast pattern (up/down/left/right)
  - 3 seconds invincibility after being hit
- **Win**: Reduce Year Beast HP from 5 to 0
- **Lose**: Your HP reaches 0

### Features

- 20×12 grid-based map (16 pixels per tile, 320×200 resolution)
- 4 directions × 4 frames character animation
- Custom VGA 256-color palette
- Stable 60 FPS frame rate

## Quick Start

### Requirements

- macOS 10.13+
- Clang compiler
- SDL2 library

```bash
# Install SDL2 using Homebrew
brew install sdl2
```

### Build and Run

```bash
# Compile
make

# Run
make run

# Clean
make clean
```

## Project Structure

### Source Code

- **main.c** - SDL2 initialization, window management, main game loop
- **game.c** - Core game logic (AI, physics, collisions, explosions)
- **render.c** - Sprite rendering and resource loading

### Game Assets

Located in `HappyQQT-ASM/game/build/` (compiled sprites) and `HappyQQT-ASM/game/res/` (original ASM resources)

## Code Statistics

- **C Code**: ~1,226 lines
- **8086 Emulator**: 52KB machine.h (300+ x86 instructions)
- **Total Size**: 2.2MB

## Controls

| Key | Action |
|-----|--------|
| ↑ | Move up |
| ↓ | Move down |
| ← | Move left |
| → | Move right |
| Space | Kick ball / Start / Return to menu |

## License

Game assets are from Tencent's "QQ Tang", used for educational purposes only.
