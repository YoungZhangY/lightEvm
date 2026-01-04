#include "test_framework.h"
#include "evm.h"
#include "instructions.h"

// 测试EVM初始化
static void test_evm_init(void) {
    TEST_START("EVM初始化");

    byte code[] = {OP_PUSH1, 0x05, OP_STOP};
    evm_t evm;

    evm_error_t result = evm_init(&evm, code, sizeof(code), 1000);

    ASSERT_EQ(EVM_SUCCESS, result);
    ASSERT_EQ(0, evm_get_pc(&evm));
    ASSERT_EQ(1000, evm_get_gas(&evm));
    ASSERT_EQ(EVM_SUCCESS, evm_get_status(&evm));
    ASSERT_FALSE(evm.running);

    // 验证代码被正确复制
    ASSERT_NOT_NULL(evm.code);
    ASSERT_EQ(sizeof(code), evm.code_size);

    evm_free(&evm);

    TEST_END();
}

// 测试算术指令：ADD
static void test_evm_add_instruction(void) {
    TEST_START("ADD指令执行");

    // 代码: PUSH1 5, PUSH1 3, ADD, STOP
    byte code[] = {
        OP_PUSH1, 0x05,
        OP_PUSH1, 0x03,
        OP_ADD,
        OP_STOP
    };

    evm_t evm;
    evm_init(&evm, code, sizeof(code), 1000);
    evm_run(&evm);

    ASSERT_EQ(EVM_SUCCESS, evm_get_status(&evm));
    ASSERT_EQ(1, stack_size(&evm.stack));

    word result;
    stack_pop(&evm.stack, &result);
    ASSERT_EQ(8, result);  // 5 + 3 = 8

    evm_free(&evm);

    TEST_END();
}

// 测试算术指令：SUB
static void test_evm_sub_instruction(void) {
    TEST_START("SUB指令执行");

    // 代码: PUSH1 5, PUSH1 3, SUB, STOP (注意：先push 5到栈底，再push 3到栈顶)
    // SUB会先弹出3(a)，再弹出5(b)，计算 b - a = 5 - 3 = 2
    byte code[] = {
        OP_PUSH1, 0x05,  // 先push 5
        OP_PUSH1, 0x03,  // 再push 3（栈顶）
        OP_SUB,          // 弹出3(a), 弹出5(b), 计算 5 - 3 = 2
        OP_STOP
    };

    evm_t evm;
    evm_init(&evm, code, sizeof(code), 1000);
    evm_run(&evm);

    ASSERT_EQ(EVM_SUCCESS, evm_get_status(&evm));

    word result;
    stack_pop(&evm.stack, &result);
    ASSERT_EQ(2, result);  // 5 - 3 = 2

    evm_free(&evm);

    TEST_END();
}

// 测试算术指令：MUL
static void test_evm_mul_instruction(void) {
    TEST_START("MUL指令执行");

    // 代码: PUSH1 4, PUSH1 5, MUL, STOP
    byte code[] = {
        OP_PUSH1, 0x04,
        OP_PUSH1, 0x05,
        OP_MUL,
        OP_STOP
    };

    evm_t evm;
    evm_init(&evm, code, sizeof(code), 1000);
    evm_run(&evm);

    ASSERT_EQ(EVM_SUCCESS, evm_get_status(&evm));

    word result;
    stack_pop(&evm.stack, &result);
    ASSERT_EQ(20, result);  // 5 * 4 = 20

    evm_free(&evm);

    TEST_END();
}

// 测试除零错误
static void test_evm_division_by_zero(void) {
    TEST_START("除零错误检测");

    // 代码: PUSH1 5, PUSH1 0, DIV, STOP
    // DIV会先弹出0(a)，再弹出5(b)，计算 b / a = 5 / 0 = 除零错误
    byte code[] = {
        OP_PUSH1, 0x05,  // 先push 5
        OP_PUSH1, 0x00,  // 再push 0（栈顶）
        OP_DIV,          // 弹出0(a), 弹出5(b), 计算 5 / 0 = 除零错误
        OP_STOP
    };

    evm_t evm;
    evm_init(&evm, code, sizeof(code), 1000);
    evm_run(&evm);

    ASSERT_EQ(EVM_ERROR_DIVISION_BY_ZERO, evm_get_status(&evm));

    evm_free(&evm);

    TEST_END();
}

// 测试比较指令：LT
static void test_evm_comparison_instructions(void) {
    TEST_START("比较指令执行");

    // 测试LT: PUSH1 5, PUSH1 3, LT, STOP
    // LT会先弹出3(a)，再弹出5(b)，计算 b < a = 5 < 3 = 0 (假)
    byte code[] = {
        OP_PUSH1, 0x05,  // 先push 5
        OP_PUSH1, 0x03,  // 再push 3（栈顶）
        OP_LT,           // 弹出3(a), 弹出5(b), 计算 5 < 3 = 0
        OP_STOP
    };

    evm_t evm;
    evm_init(&evm, code, sizeof(code), 1000);
    evm_run(&evm);

    ASSERT_EQ(EVM_SUCCESS, evm_get_status(&evm));

    word result;
    stack_pop(&evm.stack, &result);
    ASSERT_EQ(0, result);  // 5 < 3 为假

    evm_free(&evm);

    TEST_END();
}

// 测试内存操作指令
static void test_evm_memory_instructions(void) {
    TEST_START("内存操作指令");

    // 代码: PUSH1 0x42, PUSH1 0, MSTORE, PUSH1 0, MLOAD, STOP
    byte code[] = {
        OP_PUSH1, 0x42,
        OP_PUSH1, 0x00,
        OP_MSTORE,
        OP_PUSH1, 0x00,
        OP_MLOAD,
        OP_STOP
    };

    evm_t evm;
    evm_init(&evm, code, sizeof(code), 1000);
    evm_run(&evm);

    ASSERT_EQ(EVM_SUCCESS, evm_get_status(&evm));

    word result;
    stack_pop(&evm.stack, &result);
    ASSERT_EQ(0x42, result);

    // 验证内存中的数据
    word mem_value;
    memory_read_word(&evm.memory, 0, &mem_value);
    ASSERT_EQ(0x42, mem_value);

    evm_free(&evm);

    TEST_END();
}

// 测试位运算指令
static void test_evm_bitwise_instructions(void) {
    TEST_START("位运算指令");

    // 代码: PUSH1 0x0F, PUSH1 0xF0, AND, STOP
    byte code[] = {
        OP_PUSH1, 0x0F,
        OP_PUSH1, 0xF0,
        OP_AND,
        OP_STOP
    };

    evm_t evm;
    evm_init(&evm, code, sizeof(code), 1000);
    evm_run(&evm);

    ASSERT_EQ(EVM_SUCCESS, evm_get_status(&evm));

    word result;
    stack_pop(&evm.stack, &result);
    ASSERT_EQ(0, result);  // 0x0F & 0xF0 = 0x00

    evm_free(&evm);

    TEST_END();
}

// 测试DUP指令
static void test_evm_dup_instruction(void) {
    TEST_START("DUP指令执行");

    // 代码: PUSH1 0x10, PUSH1 0x20, DUP1, STOP
    byte code[] = {
        OP_PUSH1, 0x10,
        OP_PUSH1, 0x20,
        OP_DUP1,
        OP_STOP
    };

    evm_t evm;
    evm_init(&evm, code, sizeof(code), 1000);
    evm_run(&evm);

    ASSERT_EQ(EVM_SUCCESS, evm_get_status(&evm));
    ASSERT_EQ(3, stack_size(&evm.stack));

    word val1, val2, val3;
    stack_pop(&evm.stack, &val1);
    stack_pop(&evm.stack, &val2);
    stack_pop(&evm.stack, &val3);

    ASSERT_EQ(0x20, val1);  // 栈顶（复制的）
    ASSERT_EQ(0x20, val2);  // 原栈顶
    ASSERT_EQ(0x10, val3);  // 底部

    evm_free(&evm);

    TEST_END();
}

// 测试SWAP指令
static void test_evm_swap_instruction(void) {
    TEST_START("SWAP指令执行");

    // 代码: PUSH1 0x10, PUSH1 0x20, PUSH1 0x30, SWAP1, STOP
    byte code[] = {
        OP_PUSH1, 0x10,
        OP_PUSH1, 0x20,
        OP_PUSH1, 0x30,
        OP_SWAP1,
        OP_STOP
    };

    evm_t evm;
    evm_init(&evm, code, sizeof(code), 1000);
    evm_run(&evm);

    ASSERT_EQ(EVM_SUCCESS, evm_get_status(&evm));
    ASSERT_EQ(3, stack_size(&evm.stack));

    word val1, val2, val3;
    stack_pop(&evm.stack, &val1);
    stack_pop(&evm.stack, &val2);
    stack_pop(&evm.stack, &val3);

    ASSERT_EQ(0x20, val1);  // 原位置1
    ASSERT_EQ(0x30, val2);  // 原栈顶（现在位置1）
    ASSERT_EQ(0x10, val3);  // 底部

    evm_free(&evm);

    TEST_END();
}

// 测试Gas消耗
static void test_evm_gas_consumption(void) {
    TEST_START("Gas消耗计算");

    // 代码: PUSH1 1, PUSH1 2, ADD, STOP
    // 消耗: PUSH1(3) + PUSH1(3) + ADD(3) + STOP(0) = 9 gas
    byte code[] = {
        OP_PUSH1, 0x01,
        OP_PUSH1, 0x02,
        OP_ADD,
        OP_STOP
    };

    dword initial_gas = 100;
    evm_t evm;
    evm_init(&evm, code, sizeof(code), initial_gas);
    evm_run(&evm);

    ASSERT_EQ(EVM_SUCCESS, evm_get_status(&evm));
    // 初始100 - 3(PUSH1) - 3(PUSH1) - 3(ADD) = 91
    ASSERT_EQ(91, evm_get_gas(&evm));

    evm_free(&evm);

    TEST_END();
}

// 测试Gas耗尽
static void test_evm_out_of_gas(void) {
    TEST_START("Gas耗尽检测");

    // 代码需要至少10 gas
    byte code[] = {
        OP_PUSH1, 0x01,
        OP_PUSH1, 0x02,
        OP_ADD,
        OP_STOP
    };

    // 只给5 gas
    evm_t evm;
    evm_init(&evm, code, sizeof(code), 5);
    evm_run(&evm);

    ASSERT_EQ(EVM_ERROR_OUT_OF_GAS, evm_get_status(&evm));

    evm_free(&evm);

    TEST_END();
}

// 测试EVM重置
static void test_evm_reset(void) {
    TEST_START("EVM状态重置");

    byte code[] = {OP_PUSH1, 0x05, OP_ADD, OP_STOP};
    evm_t evm;
    evm_init(&evm, code, sizeof(code), 1000);

    // 运行一下
    evm_run(&evm);
    ASSERT_TRUE(stack_size(&evm.stack) > 0);

    // 重置
    evm_error_t result = evm_reset(&evm);
    ASSERT_EQ(EVM_SUCCESS, result);
    ASSERT_EQ(0, evm_get_pc(&evm));
    ASSERT_EQ(0, stack_size(&evm.stack));
    ASSERT_TRUE(stack_is_empty(&evm.stack));

    evm_free(&evm);

    TEST_END();
}

// 注册所有EVM测试
void register_evm_tests(void) {
    register_test("EVM: 初始化", test_evm_init);
    register_test("EVM: ADD指令", test_evm_add_instruction);
    register_test("EVM: SUB指令", test_evm_sub_instruction);
    register_test("EVM: MUL指令", test_evm_mul_instruction);
    register_test("EVM: 除零错误", test_evm_division_by_zero);
    register_test("EVM: 比较指令", test_evm_comparison_instructions);
    register_test("EVM: 内存操作", test_evm_memory_instructions);
    register_test("EVM: 位运算", test_evm_bitwise_instructions);
    register_test("EVM: DUP指令", test_evm_dup_instruction);
    register_test("EVM: SWAP指令", test_evm_swap_instruction);
    register_test("EVM: Gas消耗", test_evm_gas_consumption);
    register_test("EVM: Gas耗尽", test_evm_out_of_gas);
    register_test("EVM: 状态重置", test_evm_reset);
}
