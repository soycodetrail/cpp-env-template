# cpp-env-template

一个开箱即用的 C++ 项目模板，内置 VS Code 配置。克隆即可开发。

## 功能

- C++17 + CMake 构建系统
- VS Code 开箱即用配置（智能提示、格式化、构建、调试）
- clang-format 自动格式化（保存时触发）
- Catch2 测试框架（自动 FetchContent 下载）
- CMake Tasks 已配置（构建、测试）
- 调试配置已就绪（lldb）
- Git 已初始化，`.gitignore` 已配置

## 快速开始

### 前置条件

你需要安装三样东西：**C++ 编译器**、**CMake**、**VS Code 及扩展**。下面按操作系统分别说明。

---

#### 1. 安装 C++ 编译器

编译器把你写的 C++ 代码翻译成电脑能运行的程序。不同系统安装方式不同：

**macOS（苹果电脑）**

macOS 已经自带了 clang 编译器，通常不需要额外安装。打开「终端」验证一下：

```bash
clang++ --version
```

如果能输出版本信息（类似 `Apple clang version 15.x.x`），说明已经有了，可以跳过。

如果提示 `command not found`，你需要安装 Xcode 命令行工具：

```bash
xcode-select --install
```

会弹出一个对话框，点「安装」即可。安装完成后重新运行 `clang++ --version` 确认。

**Linux（Ubuntu / Debian）**

打开终端，运行：

```bash
sudo apt update
sudo apt install g++ -y
```

> `sudo` 需要输入你的系统密码，输入时屏幕不会显示字符，这是正常的，输完按回车。

安装完成后验证：

```bash
g++ --version
```

能输出版本信息即可。

**Windows**

Windows 有两种主流选择，任选其一：

- **方案 A：MSVC（微软官方编译器，推荐）**
  1. 下载 [Visual Studio Build Tools](https://visualstudio.microsoft.com/visual-cpp-build-tools/)（免费）
  2. 运行安装程序，在「工作负荷」中勾选 **「使用 C++ 的桌面开发」**
  3. 点「安装」，等待下载完成（约 2-5 GB）
  4. 安装完成后，从开始菜单打开 **「x64 Native Tools Command Prompt」**，在里面运行 `cl` 验证

- **方案 B：MinGW-w64（轻量选择）**
  1. 下载 [MSYS2](https://www.msys2.org/)（一个提供 Linux 工具的 Windows 软件）
  2. 安装完成后打开「MSYS2 UCRT64」终端，运行：
     ```bash
     pacman -S mingw-w64-ucrt-x86_64-gcc -y
     ```
  3. 把 `C:\msys64\ucrt64\bin` 添加到系统环境变量 PATH 中（搜索「Windows 编辑环境变量」可以找到教程）
  4. 打开 **新的** 命令提示符或 PowerShell，运行 `g++ --version` 验证

---

#### 2. 安装 CMake

CMake 是一个构建工具，帮你管理项目的编译过程。本项目要求版本 3.16 或更高。

先检查是否已经安装：

```bash
cmake --version
```

如果能输出版本号且 ≥ 3.16，可以跳过。否则按系统安装：

**macOS**

如果你已经安装了 Homebrew（macOS 的包管理器），直接运行：

```bash
brew install cmake
```

> 如果没有 Homebrew，先在终端运行以下命令安装：
> ```bash
> /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
> ```
> 安装过程中可能需要输入电脑密码，按提示操作即可。

安装完成后运行 `cmake --version` 确认。

**Linux（Ubuntu / Debian）**

```bash
sudo apt update
sudo apt install cmake -y
```

如果 `apt` 安装的版本太低（低于 3.16），可以用以下方式安装最新版：

```bash
# 从 Kitware 官方源安装（推荐）
sudo apt-get install ca-certificates gpg -y
gpg --dearmor -o /usr/share/keyrings/kitware-archive-keyring.gpg << EOF
$(curl -fsSL https://apt.kitware.com/keys/kitware-archive-latest.asc)
EOF
echo "deb [signed-by=/usr/share/keyrings/kitware-archive-keyring.gpg] https://apt.kitware.com/ubuntu $(lsb_release -cs) main" | sudo tee /etc/apt/sources.list.d/kitware.list >/dev/null
sudo apt update
sudo apt install cmake -y
```

安装完成后运行 `cmake --version` 确认版本 ≥ 3.16。

**Windows**

1. 访问 [cmake.org/download](https://cmake.org/download/)
2. 找到 **「Latest Release」** 下方的 Windows 安装包，下载 `cmake-x.xx.x-windows-x86_64.msi`
3. 运行安装程序
4. **重要**：在安装向导的「Install Options」页面，选择 **「Add CMake to the system PATH for all users」**（把 CMake 加到系统路径）
5. 完成安装后，打开 **新的** 命令提示符或 PowerShell，运行 `cmake --version` 验证

---

#### 3. 安装 VS Code 及扩展

**安装 VS Code**

如果还没有 VS Code，去 [code.visualstudio.com](https://code.visualstudio.com/) 下载对应系统的版本并安装。

**安装必需扩展**

打开 VS Code 后，按以下步骤安装扩展：

1. 点击左侧活动栏的 **扩展图标**（方块形状），或按快捷键 `Cmd+Shift+X`（macOS）/ `Ctrl+Shift+X`（Windows/Linux）
2. 在搜索框中分别搜索并安装以下扩展：

| 扩展名称 | 用途 | 是否必需 |
|----------|------|----------|
| **C/C++**（Microsoft 出品） | 代码智能提示、错误检查、调试 | 必需 |
| **CMake Tools**（Microsoft 出品） | 一键构建、调试，配合本项目配置 | 推荐 |

安装方法：搜索到后点「Install」按钮即可。

### 安装步骤

```bash
# 1. 克隆仓库
git clone https://github.com/<your-username>/cpp-env-template.git
cd cpp-env-template

# 2. 配置并构建
cmake -B build
cmake --build build

# 3. 运行程序
./build/cpp-env-template

# 4. 运行测试
cd build && ctest --output-on-failure
```

### VS Code 使用

1. 用 VS Code 打开项目文件夹
2. `Cmd+Shift+B`（Windows: `Ctrl+Shift+B`）→ 自动执行 CMake Configure + Build
3. `F5` → 启动调试（lldb）
4. 保存文件时自动格式化（clang-format）

## 项目结构

```
cpp-env-template/
├── .gitignore                 # Git 忽略规则
├── .vscode/
│   ├── settings.json          # VS Code C++ 配置
│   ├── tasks.json             # 构建和测试任务
│   └── launch.json            # 调试配置
├── include/
│   └── hello.h                # 头文件
├── src/
│   ├── main.cpp               # 入口文件
│   └── hello.cpp              # 实现文件
├── tests/
│   ├── CMakeLists.txt         # 测试构建配置
│   └── test_hello.cpp         # 测试文件
└── CMakeLists.txt             # 主构建配置
```

## VS Code 配置说明

`.vscode/settings.json` 已预配置：

| 功能 | 配置 | 说明 |
|------|------|------|
| 编译器 | clang++ | macOS 默认 |
| C++ 标准 | C++17 | 现代特性支持 |
| 智能提示 | clangd / cpptools | 代码补全和错误检查 |
| 格式化 | clang-format | 保存时自动格式化 |
| 构建 | CMake Tasks | `Cmd+Shift+B` 一键构建 |
| 调试 | lldb | `F5` 启动调试 |
| 测试 | Catch2 + CTest | 自动下载和发现测试 |

## 常用命令

```bash
# 配置（首次或修改 CMakeLists.txt 后）
cmake -B build

# 构建
cmake --build build

# 运行
./build/cpp-env-template

# 运行测试
cd build && ctest --output-on-failure

# 清理构建
rm -rf build
```

## 添加源文件

1. 在 `src/` 添加 `.cpp` 文件，在 `include/` 添加 `.h` 文件
2. 在根 `CMakeLists.txt` 的 `add_executable` 中添加新 `.cpp`
3. 测试文件加入 `tests/CMakeLists.txt` 的 `add_executable`
4. 重新 `cmake -B build`

## 许可证

MIT
