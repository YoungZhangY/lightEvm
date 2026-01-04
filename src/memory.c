#include "common.h"
#include "memory.h"

// 初始化内存
evm_error_t memory_init(evm_memory_t *memory) {
    if (!memory) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    memory->data = NULL;
    memory->size = 0;
    memory->allocated = 0;

    DEBUG_PRINT("内存初始化完成");
    return EVM_SUCCESS;
}

// 释放内存
evm_error_t memory_free(evm_memory_t *memory) {
    if (!memory) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    if (memory->data) {
        free(memory->data);
        memory->data = NULL;
    }
    memory->size = 0;
    memory->allocated = 0;

    DEBUG_PRINT("内存释放完成");
    return EVM_SUCCESS;
}

// 调整内存大小
evm_error_t memory_resize(evm_memory_t *memory, dword new_size) {
    if (!memory) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    CHECK_ERROR(new_size > MAX_MEMORY_SIZE, EVM_ERROR_OUT_OF_MEMORY);

    // 如果新大小超过已分配空间，重新分配
    if (new_size > memory->allocated) {
        // 按页分配，每页MEMORY_PAGE_SIZE
        dword new_allocated = ((new_size + MEMORY_PAGE_SIZE - 1) / MEMORY_PAGE_SIZE) * MEMORY_PAGE_SIZE;

        byte *new_data = realloc(memory->data, new_allocated);
        CHECK_ERROR(!new_data, EVM_ERROR_OUT_OF_MEMORY);

        // 初始化新增的内存区域
        if (memory->allocated < new_allocated) {
            memset(new_data + memory->allocated, 0, new_allocated - memory->allocated);
        }

        memory->data = new_data;
        memory->allocated = new_allocated;

        DEBUG_PRINT("内存重新分配: %u -> %u 字节 (已分配: %u)",
                   memory->size, new_size, new_allocated);
    }

    memory->size = new_size;
    return EVM_SUCCESS;
}

// 写入内存
evm_error_t memory_write(evm_memory_t *memory, dword offset, const byte *data, dword length) {
    if (!memory || !data) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    CHECK_ERROR(length == 0, EVM_SUCCESS);  // 写入0字节直接成功

    dword end_offset = offset + length;
    CHECK_ERROR(end_offset < offset, EVM_ERROR_OUT_OF_MEMORY);  // 检查溢出
    CHECK_ERROR(end_offset > MAX_MEMORY_SIZE, EVM_ERROR_OUT_OF_MEMORY);

    // 确保内存足够大
    if (end_offset > memory->size) {
        evm_error_t result = memory_resize(memory, end_offset);
        if (result != EVM_SUCCESS) {
            return result;
        }
    }

    // 复制数据
    memcpy(memory->data + offset, data, length);
    DEBUG_PRINT("内存写入: 偏移=%u, 长度=%u", offset, length);
    return EVM_SUCCESS;
}

// 读取内存
evm_error_t memory_read(const evm_memory_t *memory, dword offset, byte *data, dword length) {
    if (!memory || !data) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    CHECK_ERROR(length == 0, EVM_SUCCESS);  // 读取0字节直接成功

    dword end_offset = offset + length;
    CHECK_ERROR(end_offset < offset || end_offset > memory->size, EVM_ERROR_OUT_OF_MEMORY);

    // 复制数据
    memcpy(data, memory->data + offset, length);
    DEBUG_PRINT("内存读取: 偏移=%u, 长度=%u", offset, length);
    return EVM_SUCCESS;
}

// 写入一个字（4字节）
evm_error_t memory_write_word(evm_memory_t *memory, dword offset, word value) {
    byte data[4];
    data[0] = (value >> 24) & 0xFF;
    data[1] = (value >> 16) & 0xFF;
    data[2] = (value >> 8) & 0xFF;
    data[3] = value & 0xFF;

    return memory_write(memory, offset, data, 4);
}

// 读取一个字（4字节）
evm_error_t memory_read_word(const evm_memory_t *memory, dword offset, word *value) {
    byte data[4];
    evm_error_t result = memory_read(memory, offset, data, 4);
    if (result == EVM_SUCCESS) {
        *value = ((word)data[0] << 24) |
                 ((word)data[1] << 16) |
                 ((word)data[2] << 8) |
                 (word)data[3];
    }
    return result;
}

// 获取当前内存大小
dword memory_size(const evm_memory_t *memory) {
    return memory ? memory->size : 0;
}

// 打印内存内容
void memory_print(const evm_memory_t *memory, dword start, dword length) {
    if (!memory || !memory->data) {
        printf("内存指针为空！\n");
        return;
    }

    if (start >= memory->size) {
        printf("起始偏移超出内存范围！\n");
        return;
    }

    dword end = start + length;
    if (end > memory->size) {
        end = memory->size;
    }

    printf("=== 内存内容 (偏移: %u-%u) ===\n", start, end - 1);
    for (dword i = start; i < end; i += HEX_DUMP_BYTES_PER_LINE) {
        printf("  %04x: ", i);

        // 十六进制显示
        for (dword j = 0; j < HEX_DUMP_BYTES_PER_LINE && i + j < end; j++) {
            printf("%02x ", memory->data[i + j]);
        }

        // 补空格
        for (dword j = i + HEX_DUMP_BYTES_PER_LINE; j < i + HEX_DUMP_BYTES_PER_LINE && j < end + (HEX_DUMP_BYTES_PER_LINE - (end - start) % HEX_DUMP_BYTES_PER_LINE); j++) {
            printf("   ");
        }

        // ASCII显示
        for (dword j = 0; j < HEX_DUMP_BYTES_PER_LINE && i + j < end; j++) {
            byte c = memory->data[i + j];
            printf("%c", (c >= 32 && c <= 126) ? c : '.');
        }

        printf("\n");
    }
    printf("==============================\n");
}