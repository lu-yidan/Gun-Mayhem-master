# Ubuntu 开发环境分析报告

## 项目概述

**Gun-Mayhem** 是一个基于 **Cocos2d-x 4.0** 的 2D 射击 PVP 游戏项目，使用 **C++** 编写。

## 重要发现

### ❌ 关于 Godot

**这个项目不是 Godot 项目，不能使用 Godot 来开发。**

- 项目基于 **Cocos2d-x** 引擎（C++ 游戏引擎）
- Godot 是另一个完全不同的游戏引擎
- 两者不兼容，无法直接迁移

### ✅ Ubuntu 开发可行性

**可以在 Ubuntu 上继续开发和运行，但需要一些配置工作。**

## 当前项目状态

### 支持的平台
- ✅ **Windows** - 完全支持（当前主要平台）
- ⚠️ **Linux** - 代码中有支持，但缺少部分文件
- ❓ **macOS/iOS/Android** - Cocos2d-x 支持，但项目未配置

### 项目结构
```
Gun-Mayhem-master/
├── Classes/          # 游戏逻辑代码（C++）
├── Resources/        # 游戏资源（图片、音频等）
├── cocos2d/          # Cocos2d-x 引擎源码
├── CMakeLists.txt    # CMake 构建配置（包含 Linux 支持）
├── cmake.txt         # Windows 专用 CMake 命令
└── dist/             # Windows 编译产物
```

## 在 Ubuntu 上开发的步骤

### 1. 安装依赖

Cocos2d-x 提供了 Linux 依赖安装脚本：

```bash
cd cocos2d
chmod +x install-deps-linux.sh
./install-deps-linux.sh
```

或者手动安装：

```bash
sudo apt-get update
sudo apt-get install -y \
    libx11-dev \
    libxmu-dev \
    libglu1-mesa-dev \
    libgl2ps-dev \
    libxi-dev \
    libzip-dev \
    libpng-dev \
    libcurl4-gnutls-dev \
    libfontconfig1-dev \
    libsqlite3-dev \
    libglew-dev \
    libssl-dev \
    libgtk-3-dev \
    binutils \
    cmake \
    build-essential
```

### 2. 安装 Python 2.7（Cocos2d-x 要求）

```bash
sudo apt-get install python2.7
# 或者使用 pyenv 管理多个 Python 版本
```

### 3. 创建 Linux 项目文件

项目缺少 `proj.linux/main.cpp` 文件，需要创建：

```bash
mkdir -p proj.linux
```

然后创建 `proj.linux/main.cpp`，内容如下：

```cpp
#include "AppDelegate.h"
#include "cocos2d.h"

USING_NS_CC;

int main(int argc, char *argv[])
{
    // create the application instance
    AppDelegate app;
    return Application::getInstance()->run();
}
```

### 4. 修复 CMakeLists.txt

当前 `CMakeLists.txt` 中的路径需要调整（第39行和第51行、第58-59行）：

```cmake
# 第 39 行：修改 Cocos2d-x 路径
set(COCOS2DX_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cocos2d)
# 原路径：Advanced-Language-Programming/cocos2d

# 第 51 行：修改资源路径
set(GAME_RES_FOLDER
    "${CMAKE_CURRENT_SOURCE_DIR}/Resources"
)
# 原路径：Advanced-Language-Programming/Resources

# 第 58-59 行：修改源代码路径
file(GLOB_RECURSE GAME_SOURCE Classes/*.cpp)
file(GLOB_RECURSE GAME_HEADER Classes/*.h)
# 原路径：Advanced-Language-Programming/Classes/*
```

### 5. 构建项目

```bash
mkdir build
cd build
cmake .. -G "Unix Makefiles"
make
```

## 开发工具选择

### 推荐的 IDE/编辑器

1. **CLion** (JetBrains) - 优秀的 C++ IDE，支持 CMake
2. **Qt Creator** - 免费，支持 CMake 和 C++
3. **VS Code** - 轻量级，需要配置 C++ 扩展
4. **Code::Blocks** - 简单易用
5. **命令行 + vim/emacs** - 适合经验丰富的开发者

### 调试工具

- **GDB** - GNU 调试器（命令行）
- **Valgrind** - 内存检查工具
- **gprof** - 性能分析工具

## 迁移到 Godot 的考虑

如果你想使用 Godot 开发，需要：

1. **完全重写项目** - Godot 使用 GDScript/C#，与 C++/Cocos2d-x 完全不同
2. **重新设计架构** - 两个引擎的架构差异很大
3. **迁移资源** - 图片、音频等资源可以复用，但需要重新导入
4. **重写游戏逻辑** - 所有代码都需要用 Godot 的方式重写

**建议**：如果项目已经在 Cocos2d-x 上运行良好，继续使用 Cocos2d-x 在 Ubuntu 上开发会更高效。

## 优势与挑战

### ✅ 优势
- Cocos2d-x 原生支持 Linux
- 项目代码结构清晰
- 使用 CMake，跨平台构建友好
- C++ 代码可以在 Linux 上编译运行

### ⚠️ 挑战
- 需要创建 Linux 平台特定的入口文件
- 可能需要调整一些 Windows 特定的代码
- 依赖管理需要配置
- 调试环境需要设置

## 建议

1. **继续使用 Cocos2d-x** - 在 Ubuntu 上配置开发环境
2. **创建 Linux 构建配置** - 补充缺失的 `proj.linux/main.cpp`
3. **测试和调试** - 确保在 Linux 上正常运行
4. **考虑跨平台开发** - 保持 Windows 和 Linux 的兼容性

## 下一步行动

1. 安装必要的依赖
2. 创建 `proj.linux/main.cpp` 文件
3. 修复 `CMakeLists.txt` 中的路径问题
4. 尝试编译项目
5. 解决编译错误（如果有）
6. 测试游戏运行

---

**总结**：这个项目可以在 Ubuntu 上开发，但**不能使用 Godot**。建议继续使用 Cocos2d-x 引擎，在 Ubuntu 上配置开发环境。

