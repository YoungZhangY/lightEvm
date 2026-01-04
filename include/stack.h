#ifndef STACK_H
#define STACK_H

#include "common.h"

// EVM堆栈结构
typedef struct {
    word data[MAX_STACK_SIZE];
    int top;
} evm_stack_t;

// 堆栈操作函数声明
evm_error_t stack_init(evm_stack_t *stack);
evm_error_t stack_push(evm_stack_t *stack, word value);
evm_error_t stack_pop(evm_stack_t *stack, word *value);
evm_error_t stack_peek(const evm_stack_t *stack, int depth, word *value);
evm_error_t stack_swap(evm_stack_t *stack, int depth);  // 交换栈顶与指定深度的元素
bool stack_is_empty(const evm_stack_t *stack);
bool stack_is_full(const evm_stack_t *stack);
int stack_size(const evm_stack_t *stack);
void stack_print(const evm_stack_t *stack);

#endif // STACK_H