#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <stdbool.h>

// 测试统计
typedef struct {
    int total;
    int passed;
    int failed;
} test_stats_t;

// 全局测试统计
extern test_stats_t g_stats;

// 测试宏
#define TEST_START(name) \
    do { \
        printf("\n🧪 测试: %s\n", name); \
        printf("====================================\n"); \
    } while(0)

#define TEST_END() \
    do { \
        printf("====================================\n"); \
    } while(0)

#define ASSERT_TRUE(condition) \
    do { \
        g_stats.total++; \
        if (condition) { \
            g_stats.passed++; \
            printf("  ✅ PASS: %s\n", #condition); \
        } else { \
            g_stats.failed++; \
            printf("  ❌ FAIL: %s (line %d)\n", #condition, __LINE__); \
        } \
    } while(0)

#define ASSERT_FALSE(condition) ASSERT_TRUE(!(condition))

#define ASSERT_EQ(expected, actual) \
    do { \
        g_stats.total++; \
        __auto_type _expected = (expected); \
        __auto_type _actual = (actual); \
        if (_expected == _actual) { \
            g_stats.passed++; \
            printf("  ✅ PASS: %s == %s (%d == %d)\n", #expected, #actual, (int)(_expected), (int)(_actual)); \
        } else { \
            g_stats.failed++; \
            printf("  ❌ FAIL: %s == %s (expected %d, got %d) (line %d)\n", \
                   #expected, #actual, (int)(_expected), (int)(_actual), __LINE__); \
        } \
    } while(0)

#define ASSERT_NEQ(expected, actual) \
    do { \
        g_stats.total++; \
        __auto_type _expected = (expected); \
        __auto_type _actual = (actual); \
        if (_expected != _actual) { \
            g_stats.passed++; \
            printf("  ✅ PASS: %s != %s (%d != %d)\n", #expected, #actual, (int)(_expected), (int)(_actual)); \
        } else { \
            g_stats.failed++; \
            printf("  ❌ FAIL: %s != %s (both are %d) (line %d)\n", \
                   #expected, #actual, (int)(_expected), __LINE__); \
        } \
    } while(0)

#define ASSERT_NULL(ptr) \
    do { \
        g_stats.total++; \
        if ((ptr) == NULL) { \
            g_stats.passed++; \
            printf("  ✅ PASS: %s is NULL\n", #ptr); \
        } else { \
            g_stats.failed++; \
            printf("  ❌ FAIL: %s is not NULL (line %d)\n", #ptr, __LINE__); \
        } \
    } while(0)

#define ASSERT_NOT_NULL(ptr) \
    do { \
        g_stats.total++; \
        if ((ptr) != NULL) { \
            g_stats.passed++; \
            printf("  ✅ PASS: %s is not NULL\n", #ptr); \
        } else { \
            g_stats.failed++; \
            printf("  ❌ FAIL: %s is NULL (line %d)\n", #ptr, __LINE__); \
        } \
    } while(0)

// 测试函数类型定义
typedef void (*test_func_t)(void);

// 注册测试
void register_test(const char *name, test_func_t func);

// 运行所有测试
int run_all_tests(void);

// 打印测试统计
void print_test_summary(void);

#endif // TEST_FRAMEWORK_H
