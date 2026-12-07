# mc-lib 构建说明（Windows / VS 2026）

## 前置条件

- Visual Studio 2026（已装"C++ 桌面开发"工作负载）
- CMake（VS 自带，位于 VS 安装目录的 `CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe`）

## 关键：必须用 Developer Command Prompt

**不要**在普通 Git Bash / CMD 里直接跑 cmake——MSVC 环境变量未初始化会导致编译器探测失败。
正确入口：开始菜单搜索 **Developer Command Prompt for VS 2026**，打开它。

## 构建步骤（在 Developer Command Prompt 中执行）

```bat
cd /d C:\Users\Administrator\mc-lib
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

## 运行示例

```bat
build\Debug\example_ptp.exe
```

预期输出：

```
[mock] move to 100 @ 50 -> ok
reached = 100
```

## 运行测试（也可单独跑）

```bat
build\Debug\mc_tests.exe
```

预期：3 个用例全部 PASSED。

## 说明

- GTest 由 CMake 通过 FetchContent 首次配置时联网自动下载（v1.14.0），下载一次后缓存到 `build/_deps`，后续离线可用。
- 构建目录 `build/` 已在 `.gitignore` 中，不会提交。
- 若 `ctest` 报找不到测试，直接运行 `build\Debug\mc_tests.exe` 效果相同。
