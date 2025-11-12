#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// EVM基础类型定义
typedef uint8_t  byte;
typedef uint32_t word;  // 简化版本，实际EVM使用256位字
typedef uint64_t dword;

// 错误码定义
typedef enum {
    EVM_SUCCESS = 0,
    EVM_ERROR_STACK_OVERFLOW,
    EVM_ERROR_STACK_UNDERFLOW,
    EVM_ERROR_OUT_OF_MEMORY,
    EVM_ERROR_INVALID_OPCODE,
    EVM_ERROR_INVALID_JUMP,
    EVM_ERROR_DIVISION_BY_ZERO,
    EVM_ERROR_OUT_OF_GAS
} evm_error_t;

// 常量定义
#define MAX_STACK_SIZE 1024
#define MAX_MEMORY_SIZE 1024 * 1024  // 1MB
#define DEFAULT_GAS_LIMIT 1000000

// 调试宏
#ifdef DEBUG
    #define DEBUG_PRINT(fmt, ...) printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
    #define DEBUG_PRINT(fmt, ...)
#endif

// 错误处理宏
#define CHECK_ERROR(cond, error) \
    do { \
        if (cond) { \
            DEBUG_PRINT("Error: %s at line %d", #error, __LINE__); \
            return error; \
        } \
    } while(0)

#endif // COMMON_H