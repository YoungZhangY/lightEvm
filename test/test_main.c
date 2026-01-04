// 老王牌EVM解释器 - 主测试入口
// 此文件注册所有测试并运行测试套件

#include "test_framework.h"

// 声明测试注册函数
extern void register_stack_tests(void);
extern void register_memory_tests(void);
extern void register_evm_tests(void);

// 主函数
int main(void) {
    // 注册所有测试模块
    register_stack_tests();
    register_memory_tests();
    register_evm_tests();

    // 运行所有测试
    int result = run_all_tests();

    return result;
}
