```markdown
# NachOS_3.4
```
[![Language](https://img.shields.io/badge/language-C%2B%2B-red)](https://isocpp.org/)
[![Platform](https://img.shields.io/badge/platform-NachOS-brightgreen)](https://github.com/ucb-bar/chipyard)

基于 Nachos 教学操作系统的扩展实现。本项目在原有框架基础上，完善了 **线程管理**、**同步机制**、**文件系统** 及 **用户程序支持** 等核心操作系统功能，用于深入理解操作系统内部工作原理。

## 📖 项目背景

NachOS（Not Another Completely Heuristic Operating System）是加州大学伯克利分校开发的教学用操作系统模拟环境。本仓库在其基础上进行了功能扩展与优化，实现了从基础线程调度到用户态程序加载的完整功能链。

## ✨ 核心功能

### 1. 线程管理 (Thread Management)
- **线程创建与销毁**：实现 `Thread` 类的构造与析构，支持动态创建和回收线程控制块（TCB）。
- **线程调度优化**：改进原有的轮转调度（Round-Robin），增加优先级调度或时间片动态调整机制。
- **上下文切换**：精确实现 `SWITCH` 汇编例程，保存/恢复寄存器组、栈指针和程序计数器。

### 2. 同步机制 (Synchronization)
- **Semaphore（信号量）**：提供 `P()` 和 `V()` 操作，支持计数信号量与二值信号量，解决生产者-消费者问题。
- **临界区保护**：通过关中断 (`IntStatus`) 或锁机制，确保对共享资源的互斥访问。
- **线程同步机制**：实现 `Lock` 和 `Condition` 类，支持更高级的管程（Monitor）模型。

### 3. 文件系统 (File System)
- **文件创建**：调用 `CreateFile()` 在模拟磁盘上新建文件，并分配索引节点（inode）。
- **文件读写**：通过 `Read()` / `Write()` 系统调用支持顺序读写，维护当前文件指针。
- **文件删除**：实现 `Remove()` 接口，回收磁盘块和 inode。
- **文件管理**：维护目录结构（简单单层或两级目录），支持列出目录内容。

### 4. 用户程序与系统调用 (User Program & System Call)
- **用户程序加载**：使用 `AddrSpace` 类将可执行文件（NOFF 格式）载入内存，建立页表。
- **系统调用实现**：完成 `Halt`、`Create`、`Open`、`Read`、`Write`、`Join` 等关键系统调用的内核处理函数。
- **用户态与内核态交互**：通过异常处理入口（`ExceptionHandler`）实现模式切换，传递系统调用参数和返回值。

## 🛠️ 技术实现

| 模块 | 关键技术点 |
|------|-------------|
| 线程调度 | 优先级队列、时钟中断处理、线程栈布局 |
| 同步原语 | 原子操作、睡眠队列、信号量公平性策略 |
| 文件系统 | 位图空闲块管理、缓冲区缓存、文件控制块（FCB） |
| 用户程序 | NOFF 解析器、按需分页、系统调用汇编 stub |

## 🚀 快速开始

### 环境要求
- **操作系统**：Linux / macOS (或 WSL2)
- **编译器**：GCC 4.8+（支持 C++11）
- **构建工具**：GNU Make
- **模拟器**：`decstation-mips` 或 `spim` (nachos 原装)

### 编译与运行

```bash
# 克隆仓库
git clone https://github.com/Celore-Chan/NachOS_3.4.git
cd NachOS_3.4

# 编译核心内核 (以 MIPS 架构为例)
cd code
make clean
make

# 运行测试用例（线程调度）
./nachos -e ../test/test_threads

# 运行文件系统测试
./nachos -f -cp ../test/test_file f1
./nachos -D
```

## 📂 目录结构

```
NachOS_3.4/
├── code/
│   ├── bin/           # 程序编译结构
│   ├── filesys/       # 文件系统核心
│   ├── threads/       # 线程与调度实现
│   ├── monitor/       # 同步机制
│   ├── network/       # 基础网络连接
│   ├── userprog/      # 用户程序加载与系统调用
│   ├── test/          # 用户态测试程序
│   └── machine/       # 硬件模拟层（中断、定时器、磁盘）             
└── README.md
```

## 📝 学习要点

通过本项目可以深入理解以下操作系统概念：

- 进程与线程的区别、线程控制块的组织
- 中断屏蔽与忙等待的权衡
- 文件系统的多级索引结构
- 系统调用从用户态到内核态的全路径

## 🤝 贡献

欢迎提交 Issue 和 Pull Request。目前已知待优化点：
- 支持多级目录路径解析（如 `a/b/c.txt`）
- 增加写时复制（Copy-on-Write）的 `fork` 实现
- 实现内存映射文件（mmap）

## 📜 参考

- [Nachos 3.4 原始文档](https://www.cs.washington.edu/homes/klee/nachos/)
- 《操作系统导论》（Operating Systems: Three Easy Pieces）

---

**作者**：[Celore-Chan](https://github.com/Celore-Chan)  
**许可**：遵循 MIT 协议。  
**最后更新**：2026年6月
