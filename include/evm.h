#ifndef EVM_H
#define EVM_H

#include "common.h"
#include "stack.h"
#include "memory.h"
#include "instructions.h"

// EVM执行状态
typedef struct {
    evm_stack_t stack;           // 执行堆栈
    evm_memory_t memory;         // 内存
    byte *code;                  // 字节码
    dword code_size;            // 字节码大小
    dword pc;                   // 程序计数器
    dword gas;                  // 剩余gas
    evm_error_t status;         // 执行状态
    bool running;               // 是否正在运行
} evm_t;

// EVM初始化和清理函数
evm_error_t evm_init(evm_t *evm, const byte *code, dword code_size, dword gas_limit);
evm_error_t evm_free(evm_t *evm);

// EVM执行函数
evm_error_t evm_step(evm_t *evm);          // 执行一条指令
evm_error_t evm_run(evm_t *evm);           // 运行直到停止
evm_error_t evm_reset(evm_t *evm);         // 重置EVM状态

// 状态查询函数
dword evm_get_pc(const evm_t *evm);
dword evm_get_gas(const evm_t *evm);
evm_error_t evm_get_status(const evm_t *evm);
const evm_stack_t* evm_get_stack(const evm_t *evm);
const evm_memory_t* evm_get_memory(const evm_t *evm);

// 调试和输出函数
void evm_print_state(const evm_t *evm);
void evm_print_stack(const evm_t *evm);
void evm_print_memory(const evm_t *evm, dword start, dword length);

#endif // EVM_H