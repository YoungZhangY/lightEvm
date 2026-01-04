#include "test_framework.h"
#include "stack.h"

// 测试堆栈初始化
static void test_stack_init(void) {
    TEST_START("堆栈初始化");

    evm_stack_t stack;
    evm_error_t result = stack_init(&stack);

    ASSERT_EQ(EVM_SUCCESS, result);
    ASSERT_EQ(-1, stack.top);
    ASSERT_TRUE(stack_is_empty(&stack));
    ASSERT_FALSE(stack_is_full(&stack));
    ASSERT_EQ(0, stack_size(&stack));

    TEST_END();
}

// 测试堆栈推入和弹出
static void test_stack_push_pop(void) {
    TEST_START("堆栈推入和弹出");

    evm_stack_t stack;
    stack_init(&stack);

    // 测试推入
    word value1 = 0x12345678;
    word value2 = 0xABCDEF00;
    word value3 = 0x00000001;

    ASSERT_EQ(EVM_SUCCESS, stack_push(&stack, value1));
    ASSERT_EQ(1, stack_size(&stack));
    ASSERT_FALSE(stack_is_empty(&stack));

    ASSERT_EQ(EVM_SUCCESS, stack_push(&stack, value2));
    ASSERT_EQ(2, stack_size(&stack));

    ASSERT_EQ(EVM_SUCCESS, stack_push(&stack, value3));
    ASSERT_EQ(3, stack_size(&stack));

    // 测试弹出（LIFO）
    word popped;
    ASSERT_EQ(EVM_SUCCESS, stack_pop(&stack, &popped));
    ASSERT_EQ(value3, popped);
    ASSERT_EQ(2, stack_size(&stack));

    ASSERT_EQ(EVM_SUCCESS, stack_pop(&stack, &popped));
    ASSERT_EQ(value2, popped);
    ASSERT_EQ(1, stack_size(&stack));

    ASSERT_EQ(EVM_SUCCESS, stack_pop(&stack, &popped));
    ASSERT_EQ(value1, popped);
    ASSERT_EQ(0, stack_size(&stack));
    ASSERT_TRUE(stack_is_empty(&stack));

    TEST_END();
}

// 测试堆栈溢出
static void test_stack_overflow(void) {
    TEST_START("堆栈溢出检测");

    evm_stack_t stack;
    stack_init(&stack);

    // 填满堆栈
    for (int i = 0; i < MAX_STACK_SIZE; i++) {
        ASSERT_EQ(EVM_SUCCESS, stack_push(&stack, (word)i));
    }

    ASSERT_TRUE(stack_is_full(&stack));
    ASSERT_EQ(MAX_STACK_SIZE, stack_size(&stack));

    // 尝试推入超过限制
    ASSERT_EQ(EVM_ERROR_STACK_OVERFLOW, stack_push(&stack, 999));

    TEST_END();
}

// 测试堆栈下溢
static void test_stack_underflow(void) {
    TEST_START("堆栈下溢检测");

    evm_stack_t stack;
    stack_init(&stack);

    // 尝试从空堆栈弹出
    word value;
    ASSERT_EQ(EVM_ERROR_STACK_UNDERFLOW, stack_pop(&stack, &value));

    // 推入一个元素后再弹出两次
    stack_push(&stack, 123);
    ASSERT_EQ(EVM_SUCCESS, stack_pop(&stack, &value));
    ASSERT_EQ(EVM_ERROR_STACK_UNDERFLOW, stack_pop(&stack, &value));

    TEST_END();
}

// 测试堆栈查看（peek）
static void test_stack_peek(void) {
    TEST_START("堆栈查看（peek）");

    evm_stack_t stack;
    stack_init(&stack);

    // 推入一些值
    stack_push(&stack, 100);
    stack_push(&stack, 200);
    stack_push(&stack, 300);

    word value;

    // 查看栈顶（depth=0）
    ASSERT_EQ(EVM_SUCCESS, stack_peek(&stack, 0, &value));
    ASSERT_EQ(300, value);

    // 查看第二个元素（depth=1）
    ASSERT_EQ(EVM_SUCCESS, stack_peek(&stack, 1, &value));
    ASSERT_EQ(200, value);

    // 查看第三个元素（depth=2）
    ASSERT_EQ(EVM_SUCCESS, stack_peek(&stack, 2, &value));
    ASSERT_EQ(100, value);

    // 确保peek不会弹出元素
    ASSERT_EQ(3, stack_size(&stack));

    TEST_END();
}

// 测试堆栈交换（swap）
static void test_stack_swap(void) {
    TEST_START("堆栈交换（swap）");

    evm_stack_t stack;
    stack_init(&stack);

    // 推入测试值
    stack_push(&stack, 100);  // 位置0
    stack_push(&stack, 200);  // 位置1
    stack_push(&stack, 300);  // 位置2（栈顶）

    word value;

    // 测试SWAP1（交换栈顶和位置1）
    ASSERT_EQ(EVM_SUCCESS, stack_swap(&stack, 1));
    ASSERT_EQ(EVM_SUCCESS, stack_peek(&stack, 0, &value));
    ASSERT_EQ(200, value);  // 栈顶现在是200
    ASSERT_EQ(EVM_SUCCESS, stack_peek(&stack, 1, &value));
    ASSERT_EQ(300, value);  // 位置1现在是300

    // 测试SWAP2（交换栈顶和位置2）
    ASSERT_EQ(EVM_SUCCESS, stack_swap(&stack, 2));
    ASSERT_EQ(EVM_SUCCESS, stack_peek(&stack, 0, &value));
    ASSERT_EQ(100, value);  // 栈顶现在是100
    ASSERT_EQ(EVM_SUCCESS, stack_peek(&stack, 2, &value));
    ASSERT_EQ(200, value);  // 位置2现在是200

    // 测试无效深度
    ASSERT_EQ(EVM_ERROR_INVALID_OPCODE, stack_swap(&stack, 0));   // 深度太小
    ASSERT_EQ(EVM_ERROR_INVALID_OPCODE, stack_swap(&stack, 17));  // 深度太大

    // 测试元素不足的情况
    evm_stack_t small_stack;
    stack_init(&small_stack);
    stack_push(&small_stack, 1);
    ASSERT_EQ(EVM_ERROR_STACK_UNDERFLOW, stack_swap(&small_stack, 2));

    TEST_END();
}

// 测试边界条件
static void test_stack_boundary(void) {
    TEST_START("堆栈边界条件");

    evm_stack_t stack;
    stack_init(&stack);

    // 测试NULL指针
    ASSERT_EQ(EVM_ERROR_INVALID_OPCODE, stack_push(NULL, 100));
    ASSERT_EQ(EVM_ERROR_INVALID_OPCODE, stack_pop(NULL, &(word){0}));
    ASSERT_EQ(EVM_ERROR_INVALID_OPCODE, stack_peek(NULL, 0, &(word){0}));

    // 测试负数深度
    word value;
    ASSERT_EQ(EVM_ERROR_INVALID_OPCODE, stack_peek(&stack, -1, &value));

    // 测试超大深度
    stack_push(&stack, 100);
    ASSERT_EQ(EVM_ERROR_STACK_UNDERFLOW, stack_peek(&stack, 999, &value));

    TEST_END();
}

// 注册所有stack测试
void register_stack_tests(void) {
    register_test("Stack: 初始化", test_stack_init);
    register_test("Stack: 推入和弹出", test_stack_push_pop);
    register_test("Stack: 溢出检测", test_stack_overflow);
    register_test("Stack: 下溢检测", test_stack_underflow);
    register_test("Stack: 查看元素", test_stack_peek);
    register_test("Stack: 交换元素", test_stack_swap);
    register_test("Stack: 边界条件", test_stack_boundary);
}
