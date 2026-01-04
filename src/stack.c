#include "stack.h"

// 初始化堆栈
evm_error_t stack_init(evm_stack_t *stack) {
    if (!stack) {
        return EVM_ERROR_INVALID_OPCODE;  // 用这个错误码凑合
    }

    stack->top = -1;
    memset(stack->data, 0, sizeof(stack->data));

    DEBUG_PRINT("堆栈初始化完成");
    return EVM_SUCCESS;
}

// 推入堆栈
evm_error_t stack_push(evm_stack_t *stack, word value) {
    if (!stack) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    CHECK_ERROR(stack_is_full(stack), EVM_ERROR_STACK_OVERFLOW);

    stack->top++;
    stack->data[stack->top] = value;

    DEBUG_PRINT("堆栈推入: 0x%x (位置: %d)", value, stack->top);
    return EVM_SUCCESS;
}

// 弹出堆栈
evm_error_t stack_pop(evm_stack_t *stack, word *value) {
    if (!stack || !value) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    CHECK_ERROR(stack_is_empty(stack), EVM_ERROR_STACK_UNDERFLOW);

    *value = stack->data[stack->top];
    stack->top--;

    DEBUG_PRINT("堆栈弹出: 0x%x (位置: %d)", *value, stack->top + 1);
    return EVM_SUCCESS;
}

// 查看堆栈元素（不弹出）
evm_error_t stack_peek(const evm_stack_t *stack, int depth, word *value) {
    if (!stack || !value || depth < 0) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    int index = stack->top - depth;
    CHECK_ERROR(index < 0, EVM_ERROR_STACK_UNDERFLOW);

    *value = stack->data[index];
    DEBUG_PRINT("堆栈查看[%d]: 0x%x", depth, *value);
    return EVM_SUCCESS;
}

// 交换栈顶元素与指定深度的元素
evm_error_t stack_swap(evm_stack_t *stack, int depth) {
    if (!stack) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    // depth为1表示交换栈顶和栈顶下方的第1个元素
    if (depth < 1 || depth > 16) {
        DEBUG_PRINT("SWAP: 无效的深度 %d (有效范围: 1-16)", depth);
        return EVM_ERROR_INVALID_OPCODE;
    }

    // 检查堆栈是否有足够的元素
    if (stack->top < depth) {
        DEBUG_PRINT("SWAP: 堆栈元素不足，当前深度=%d, 需要=%d", stack->top + 1, depth + 1);
        return EVM_ERROR_STACK_UNDERFLOW;
    }

    // 交换元素
    word temp = stack->data[stack->top];
    stack->data[stack->top] = stack->data[stack->top - depth];
    stack->data[stack->top - depth] = temp;

    DEBUG_PRINT("堆栈交换: 位置%d <-> 位置%d", stack->top, stack->top - depth);
    return EVM_SUCCESS;
}

// 检查堆栈是否为空
bool stack_is_empty(const evm_stack_t *stack) {
    return stack ? stack->top < 0 : true;
}

// 检查堆栈是否已满
bool stack_is_full(const evm_stack_t *stack) {
    return stack ? stack->top >= MAX_STACK_SIZE - 1 : true;
}

// 获取堆栈大小
int stack_size(const evm_stack_t *stack) {
    return stack ? stack->top + 1 : 0;
}

// 打印堆栈内容
void stack_print(const evm_stack_t *stack) {
    if (!stack) {
        printf("堆栈指针为空！\n");
        return;
    }

    printf("=== 堆栈内容 (大小: %d/%d) ===\n", stack_size(stack), MAX_STACK_SIZE);
    if (stack_is_empty(stack)) {
        printf("  [空]\n");
    } else {
        for (int i = stack->top; i >= 0; i--) {
            printf("  [%d] 0x%08x (%u)\n", i, stack->data[i], stack->data[i]);
        }
    }
    printf("================================\n");
}