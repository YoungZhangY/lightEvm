#include "test_framework.h"
#include <stdlib.h>
#include <string.h>

// 最大测试数量
#define MAX_TESTS 100

// 测试注册表
typedef struct {
    const char *name;
    test_func_t func;
} test_entry_t;

static test_entry_t g_test_registry[MAX_TESTS];
static int g_test_count = 0;

// 全局测试统计
test_stats_t g_stats = {0, 0, 0};

// 注册测试
void register_test(const char *name, test_func_t func) {
    if (g_test_count < MAX_TESTS) {
        g_test_registry[g_test_count].name = name;
        g_test_registry[g_test_count].func = func;
        g_test_count++;
    } else {
        printf("⚠️  警告: 测试数量超过最大限制 %d\n", MAX_TESTS);
    }
}

// 运行所有测试
int run_all_tests(void) {
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║   老王牌EVM解释器 - 单元测试套件      ║\n");
    printf("║   作者：老王（暴躁程序员）            ║\n");
    printf("╚════════════════════════════════════════╝\n");
    printf("\n");

    // 重置统计
    g_stats.total = 0;
    g_stats.passed = 0;
    g_stats.failed = 0;

    // 运行所有注册的测试
    for (int i = 0; i < g_test_count; i++) {
        printf("📋 测试套件 %d/%d: %s\n", i + 1, g_test_count, g_test_registry[i].name);
        g_test_registry[i].func();
        printf("\n");
    }

    // 打印总结
    print_test_summary();

    return (g_stats.failed == 0) ? 0 : 1;
}

// 打印测试统计
void print_test_summary(void) {
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║           测试总结统计                 ║\n");
    printf("╠════════════════════════════════════════╣\n");
    printf("║  总测试数: %3d                        ║\n", g_stats.total);
    printf("║  通过数量: %3d ✅                     ║\n", g_stats.passed);
    printf("║  失败数量: %3d ❌                     ║\n", g_stats.failed);
    printf("╠════════════════════════════════════════╣\n");

    if (g_stats.failed == 0) {
        printf("║  结果: 🎉 所有测试通过！              ║\n");
    } else {
        printf("║  结果: ⚠️  有 %d 个测试失败            ║\n", g_stats.failed);
    }

    printf("╚════════════════════════════════════════╝\n");
    printf("\n");
}

