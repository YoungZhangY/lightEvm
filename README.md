# Light EVM-C

一个轻量级的以太坊虚拟机（EVM）C语言解释器实现。

## 项目目标

- 实现一个精简但功能完整的EVM解释器
- 支持基础算术、逻辑操作、控制流指令
- 内存管理和堆栈操作
- 提供简单的测试和验证框架

## 项目结构

```
light-evm-c/
├── src/
│   ├── evm.c          # EVM核心执行引擎
│   ├── instructions.c # 指令集实现
│   ├── stack.c        # 堆栈操作
│   ├── memory.c       # 内存管理
│   └── utils.c        # 工具函数
├── include/
│   ├── evm.h          # EVM核心头文件
│   ├── instructions.h # 指令集定义
│   ├── stack.h        # 堆栈结构定义
│   ├── memory.h       # 内存结构定义
│   └── common.h       # 通用定义
├── test/
│   ├── test_basic.c   # 基础功能测试
│   └── test_instructions.c # 指令测试
└── docs/
    └── design.md      # 设计文档
```

## 开发计划

1. ✅ 项目架构设计
2. ⏳ 基础数据结构实现
3. ⏳ EVM核心执行引擎
4. ⏳ 指令集实现
5. ⏳ 测试用例开发

## 编译运行

```bash
make
./light-evm
```

## 作者

老王 - 专门写高质量代码的暴躁程序员