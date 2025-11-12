#include "evm.h"

// 简单的测试用例
int main() {
    printf("=== 老王牌轻量级EVM解释器 v1.0 ===\n\n");

    // 测试用例1: 简单的算术运算 (2 + 3 = 5)
    printf("测试1: 2 + 3 = ?\n");
    byte test1_code[] = {
        OP_PUSH1, 0x02,  // PUSH1 2
        OP_PUSH1, 0x03,  // PUSH1 3
        OP_ADD,          // ADD
        OP_STOP          // STOP
    };

    evm_t evm1;
    if (evm_init(&evm1, test1_code, sizeof(test1_code), 1000) != EVM_SUCCESS) {
        printf("初始化失败！\n");
        return 1;
    }

    printf("执行前状态:\n");
    evm_print_state(&evm1);

    evm_error_t result = evm_run(&evm1);

    printf("\n执行后状态:\n");
    evm_print_state(&evm1);
    evm_print_stack(&evm1);

    printf("执行结果: %s\n", (result == EVM_SUCCESS) ? "成功" : "失败");
    evm_free(&evm1);

    printf("\n===================================\n\n");

    // 测试用例2: 比较运算 (5 > 3)
    printf("测试2: 5 > 3 ?\n");
    byte test2_code[] = {
        OP_PUSH1, 0x05,  // PUSH1 5
        OP_PUSH1, 0x03,  // PUSH1 3
        OP_GT,           // GT
        OP_STOP          // STOP
    };

    evm_t evm2;
    if (evm_init(&evm2, test2_code, sizeof(test2_code), 1000) != EVM_SUCCESS) {
        printf("初始化失败！\n");
        return 1;
    }

    printf("执行前状态:\n");
    evm_print_state(&evm2);

    result = evm_run(&evm2);

    printf("\n执行后状态:\n");
    evm_print_state(&evm2);
    evm_print_stack(&evm2);

    printf("执行结果: %s\n", (result == EVM_SUCCESS) ? "成功" : "失败");
    evm_free(&evm2);

    printf("\n===================================\n\n");

    // 测试用例3: 内存操作
    printf("测试3: 内存存储和读取\n");
    byte test3_code[] = {
        OP_PUSH1, 0x42,  // PUSH1 0x42
        OP_PUSH1, 0x00,  // PUSH1 0 (偏移地址)
        OP_MSTORE,       // MSTORE (将0x42存储到偏移0)
        OP_PUSH1, 0x00,  // PUSH1 0 (偏移地址)
        OP_MLOAD,        // MLOAD (从偏移0读取)
        OP_STOP          // STOP
    };

    evm_t evm3;
    if (evm_init(&evm3, test3_code, sizeof(test3_code), 1000) != EVM_SUCCESS) {
        printf("初始化失败！\n");
        return 1;
    }

    printf("执行前状态:\n");
    evm_print_state(&evm3);

    result = evm_run(&evm3);

    printf("\n执行后状态:\n");
    evm_print_state(&evm3);
    evm_print_stack(&evm3);
    evm_print_memory(&evm3, 0, 16);

    printf("执行结果: %s\n", (result == EVM_SUCCESS) ? "成功" : "失败");
    evm_free(&evm3);

    printf("\n===================================\n\n");

    // 测试用例4: 位运算
    printf("测试4: 位运算 (0x0F & 0xF0 = 0x00)\n");
    byte test4_code[] = {
        OP_PUSH1, 0x0F,  // PUSH1 0x0F
        OP_PUSH1, 0xF0,  // PUSH1 0xF0
        OP_AND,          // AND
        OP_STOP          // STOP
    };

    evm_t evm4;
    if (evm_init(&evm4, test4_code, sizeof(test4_code), 1000) != EVM_SUCCESS) {
        printf("初始化失败！\n");
        return 1;
    }

    printf("执行前状态:\n");
    evm_print_state(&evm4);

    result = evm_run(&evm4);

    printf("\n执行后状态:\n");
    evm_print_state(&evm4);
    evm_print_stack(&evm4);

    printf("执行结果: %s\n", (result == EVM_SUCCESS) ? "成功" : "失败");
    evm_free(&evm4);

    printf("\n=== 所有测试完成 ===\n");
    return 0;
}