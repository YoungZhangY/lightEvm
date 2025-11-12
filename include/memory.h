#ifndef MEMORY_H
#define MEMORY_H

#include "common.h"

// EVM内存结构
typedef struct {
    byte *data;
    dword size;
    dword allocated;  // 实际分配的内存大小
} evm_memory_t;

// 内存操作函数声明
evm_error_t memory_init(evm_memory_t *memory);
evm_error_t memory_free(evm_memory_t *memory);
evm_error_t memory_resize(evm_memory_t *memory, dword new_size);
evm_error_t memory_write(evm_memory_t *memory, dword offset, const byte *data, dword length);
evm_error_t memory_read(const evm_memory_t *memory, dword offset, byte *data, dword length);
evm_error_t memory_write_word(evm_memory_t *memory, dword offset, word value);
evm_error_t memory_read_word(const evm_memory_t *memory, dword offset, word *value);
dword memory_size(const evm_memory_t *memory);
void memory_print(const evm_memory_t *memory, dword start, dword length);

#endif // MEMORY_H