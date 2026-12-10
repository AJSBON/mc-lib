# mc-lib
> ⚠️ 已归档：方向调整至 MotionPlatform（Qt 5.12 + qmake），本仓库不再投入。SPSC / 内存序内容保留为第 14–17 周多线程章节的参考。
> 分层可复用的运动控制中间层 SDK（学习 / 作品向）——「应用层二次封装 → 平台 / 内核层研发」转型第一年的主线作品。

<!-- CI 徽章：等 CMake + CTest 工作流跑通后再取消注释
[![build](https://github.com/AJSON/mc-lib/actions/workflows/cmake.yml/badge.svg)](https://github.com/AJSON/mc-lib/actions/workflows/cmake.yml)
-->

## 1. 项目简介

**一句话定位**：把散落的运控 API 抽象成统一、可 mock、可单测的 C++ 中间层；先用桩跑通架构，再接真实驱动。

- **目标**：指令接口层 → 调度层 → 驱动桩（mock）三层分离；集成 / 简版实现 S 曲线加减速与电子齿轮；用 Python 数值对拍验证。
- **非目标（明确边界）**：不做从零的轨迹规划算法推导；不放任何公司内部代码 / 头文件 / 文档；不做 Web / 云方向。
- **技术栈**：C++17、CMake、GTest、Python（NumPy / Matplotlib）、后续计划接入 SOEM 与 Preempt-RT。
- **产生背景**：对应《运控平台研发转型年度计划》阶段 0 / Q1 验收项。

## 2. 目录结构

```
mc-lib/
├── cmake/            # CMake 辅助脚本
├── include/mc/       # 公共接口头文件（指令接口层）
├── src/              # 实现（调度层、驱动桩）
├── tests/            # GTest 单元测试
├── sim/              # Python 数值对拍脚本
├── examples/         # 最小可运行示例
├── docs/             # 设计决策记录（为什么这么设计）
└── README.md
```

## 3. 安装与运行

**依赖**：CMake ≥ 3.16、支持 C++17 的编译器、Python 3 + NumPy / Matplotlib（仅仿真对拍需要）。

```bash
git clone https://github.com/AJSON/mc-lib.git
cd mc-lib
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Windows（MSVC，在 Developer PowerShell 中执行）：

```powershell
git clone https://github.com/AJSON/mc-lib.git
cd mc-lib
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

仿真对拍（Q1 后随模块补齐）：

```bash
python sim/compare_s_curve.py
```

## 4. 使用示例

> 下方为**接口意图示例**，阶段 0 骨架跑通后必须替换为实际可编译代码，并附上预期输出。

```cpp
#include <mc/mc.hpp>

int main() {
    mc::MotionController ctrl;               // 调度层
    ctrl.set_driver(std::make_unique<mc::MockDriver>());  // 驱动桩
    mc::PtPCommand cmd{/* target = */ 100.0, /* vel = */ 50.0};
    auto result = ctrl.execute(cmd);
    return result.ok ? 0 : 1;
}
```

预期输出：`[mock] move to 100.0 @ 50.0 -> ok`

## 5. 验收标准（可勾选，对照检查）

### 5.1 仓库完整性

- [ ] 仓库名 `mc-lib`，Public，描述已填写
- [ ] README / `.gitignore`（C++ 模板 + CMake 条目）/ MIT `LICENSE` 均已初始化
- [ ] Topics 已配置（≥6 个），Issues 已开启
- [ ] 本地 clone 成功，首次提交已 push，网页可正常显示 README

### 5.2 README 达标

- [ ] 第 1 节含一句话定位、目标 / 范围、非目标边界、技术栈关键词
- [ ] 第 2 节目录结构与实际仓库一致
- [ ] 第 3 节依赖版本明确，`clone → configure → build → test` 命令实测可复制跑通
- [ ] 第 4 节为**可编译**示例，并标注预期输出（不允许长期占位）
- [ ] 第 6 节贡献说明含提交规范、PR 要求与 AI 协作红线
- [ ] 第 7 节许可证信息与 `LICENSE` 文件一致
- [ ] 第 8 节周记入口已建立，与年度计划复盘机制对齐

### 5.3 阶段 0 / Q1 技术验收

- [x] CMake + GTest 骨架跑通，首个单测通过
- [x] 分层骨架跑通「点到点指令 → 调度 → 桩」全链路
- [x] 无锁 SPSC 队列实现 + 单测 + 内存序选择说明
- [ ] 核心模块测试覆盖率 ≥ 70%
- [ ] 首条「我否决了 AI 的什么」周记已记录

**判定规则**：5.1 与 5.2 全部勾选才算「建仓完成」；5.3 按季度推进，不得提前勾选。任一项未达标不进入阶段 0 第 2 项任务。

## 6. 贡献说明

本仓库为个人学习作品，欢迎通过 Issue 讨论、通过 PR 改进。

- **提交信息规范**：`feat` / `fix` / `test` / `docs` / `chore` + 简短说明。
- **PR 要求**：必须包含测试或验证说明（跑通了什么、数据是什么）。
- **AI 协作红线**：流程固定为「AI 生成 → 我审 → 对拍验证」；核心架构与算法由本人实现；**严禁提交公司内部代码、文档、头文件、现场信息**。

## 7. 许可证

MIT License — 详见仓库根目录 `LICENSE` 文件。第三方开源依赖（GTest、SOEM 等）按其各自许可证使用，引用处注明来源。

## 8. 进度记录

周记统一放在 Issue 标签 `weekly-log`，每条固定三问：

1. 本周跑通了什么（可演示）？
2. 我否决 / 修正了 AI 的什么（能力证据）？
3. 下周要砍掉什么（取舍）？
