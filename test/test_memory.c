#include "test_framework.h"
#include "memory.h"
#include <string.h>

// 测试内存初始化
static void test_memory_init(void) {
    TEST_START("内存初始化");

    evm_memory_t memory;
    evm_error_t result = memory_init(&memory);

    ASSERT_EQ(EVM_SUCCESS, result);
    ASSERT_NULL(memory.data);
    ASSERT_EQ(0, memory.size);
    ASSERT_EQ(0, memory.allocated);
    ASSERT_EQ(0, memory_size(&memory));

    memory_free(&memory);

    TEST_END();
}

// 测试内存写入和读取
static void test_memory_write_read(void) {
    TEST_START("内存写入和读取");

    evm_memory_t memory;
    memory_init(&memory);

    // 写入一些数据
    byte write_data[4] = {0x12, 0x34, 0x56, 0x78};
    evm_error_t result = memory_write(&memory, 0, write_data, 4);

    ASSERT_EQ(EVM_SUCCESS, result);
    ASSERT_EQ(4, memory.size);

    // 读取数据
    byte read_data[4];
    result = memory_read(&memory, 0, read_data, 4);

    ASSERT_EQ(EVM_SUCCESS, result);
    ASSERT_EQ(0, memcmp(write_data, read_data, 4));

    memory_free(&memory);

    TEST_END();
}

// 测试内存自动扩展
static void test_memory_resize(void) {
    TEST_START("内存自动扩展");

    evm_memory_t memory;
    memory_init(&memory);

    // 写入数据，触发内存分配
    byte data[100];
    memset(data, 0xAB, 100);

    evm_error_t result = memory_write(&memory, 0, data, 100);
    ASSERT_EQ(EVM_SUCCESS, result);
    ASSERT_EQ(100, memory.size);
    ASSERT_TRUE(memory.allocated >= 100);

    // 验证内存按页分配（4KB对齐）
    ASSERT_EQ(0, memory.allocated % MEMORY_PAGE_SIZE);

    // 继续扩展内存
    result = memory_write(&memory, 100, data, 100);
    ASSERT_EQ(EVM_SUCCESS, result);
    ASSERT_EQ(200, memory.size);

    memory_free(&memory);

    TEST_END();
}

// 测试内存限制
static void test_memory_limit(void) {
    TEST_START("内存大小限制");

    evm_memory_t memory;
    memory_init(&memory);

    // 尝试分配超过MAX_MEMORY_SIZE的内存
    byte data[100];
    dword huge_size = MAX_MEMORY_SIZE + 1000;

    evm_error_t result = memory_write(&memory, 0, data, huge_size);
    ASSERT_EQ(EVM_ERROR_OUT_OF_MEMORY, result);

    memory_free(&memory);

    TEST_END();
}

// 测试字写入和读取
static void test_memory_word_operations(void) {
    TEST_START("字写入和读取");

    evm_memory_t memory;
    memory_init(&memory);

    // 写入一个字（大端序）
    word value = 0x12345678;
    evm_error_t result = memory_write_word(&memory, 0, value);

    ASSERT_EQ(EVM_SUCCESS, result);
    ASSERT_EQ(4, memory.size);

    // 读取字
    word read_value;
    result = memory_read_word(&memory, 0, &read_value);

    ASSERT_EQ(EVM_SUCCESS, result);
    ASSERT_EQ(value, read_value);

    // 验证字节序
    ASSERT_EQ(0x12, memory.data[0]);
    ASSERT_EQ(0x34, memory.data[1]);
    ASSERT_EQ(0x56, memory.data[2]);
    ASSERT_EQ(0x78, memory.data[3]);

    memory_free(&memory);

    TEST_END();
}

// 测试非连续写入
static void test_memory_non_continuous_write(void) {
    TEST_START("非连续内存写入");

    evm_memory_t memory;
    memory_init(&memory);

    // 在偏移0写入
    byte data1[4] = {0x11, 0x22, 0x33, 0x44};
    memory_write(&memory, 0, data1, 4);

    // 在偏移100写入（应该自动扩展）
    byte data2[4] = {0xAA, 0xBB, 0xCC, 0xDD};
    evm_error_t result = memory_write(&memory, 100, data2, 4);

    ASSERT_EQ(EVM_SUCCESS, result);
    ASSERT_EQ(104, memory.size);  // 100 + 4

    // 验证两个位置的数据都正确
    byte read1[4], read2[4];
    memory_read(&memory, 0, read1, 4);
    memory_read(&memory, 100, read2, 4);

    ASSERT_EQ(0, memcmp(data1, read1, 4));
    ASSERT_EQ(0, memcmp(data2, read2, 4));

    memory_free(&memory);

    TEST_END();
}

// 测试边界条件
static void test_memory_boundary(void) {
    TEST_START("内存边界条件");

    evm_memory_t memory;
    memory_init(&memory);

    // 写入一些数据
    byte data[10] = {0};
    memory_write(&memory, 0, data, 10);

    // 测试读取越界
    byte read_buf[10];
    ASSERT_EQ(EVM_ERROR_OUT_OF_MEMORY, memory_read(&memory, 5, read_buf, 10));

    // 测试NULL指针
    ASSERT_EQ(EVM_ERROR_INVALID_OPCODE, memory_write(NULL, 0, data, 10));
    ASSERT_EQ(EVM_ERROR_INVALID_OPCODE, memory_read(&memory, 0, NULL, 10));

    // 测试零长度操作（应该成功）
    ASSERT_EQ(EVM_SUCCESS, memory_write(&memory, 0, data, 0));
    ASSERT_EQ(EVM_SUCCESS, memory_read(&memory, 0, read_buf, 0));

    memory_free(&memory);

    TEST_END();
}

// 测试内存清零
static void test_memory_zero_initialization(void) {
    TEST_START("内存清零初始化");

    evm_memory_t memory;
    memory_init(&memory);

    // 写入数据
    byte data[100];
    memset(data, 0xAB, 100);
    memory_write(&memory, 0, data, 100);

    // 扩展内存（新分配的部分应该被清零）
    memory_resize(&memory, 5000);

    // 验证新分配的内存是零
    for (dword i = 100; i < memory.size; i++) {
        ASSERT_EQ(0, memory.data[i]);
    }

    memory_free(&memory);

    TEST_END();
}

// 注册所有memory测试
void register_memory_tests(void) {
    register_test("Memory: 初始化", test_memory_init);
    register_test("Memory: 写入和读取", test_memory_write_read);
    register_test("Memory: 自动扩展", test_memory_resize);
    register_test("Memory: 大小限制", test_memory_limit);
    register_test("Memory: 字操作", test_memory_word_operations);
    register_test("Memory: 非连续写入", test_memory_non_continuous_write);
    register_test("Memory: 边界条件", test_memory_boundary);
    register_test("Memory: 清零初始化", test_memory_zero_initialization);
}
