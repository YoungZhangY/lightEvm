#include "evm.h"

// 安全的算术运算（检查除零）
static inline bool safe_divide(word a, word b, word *result) {
    if (b == 0) return false;
    *result = a / b;
    return true;
}

static inline bool safe_modulo(word a, word b, word *result) {
    if (b == 0) return false;
    *result = a % b;
    return true;
}

// 执行指令的主函数
evm_error_t execute_instruction(evm_t *evm, opcode_t opcode) {
    evm_stack_t *stack = &evm->stack;
    evm_memory_t *memory = &evm->memory;
    const byte *code = evm->code;
    dword code_size = evm->code_size;
    dword *pc = &evm->pc;

    word a, b, result;
    evm_error_t err;

    switch (opcode) {
        // 停止指令
        case OP_STOP:
            DEBUG_PRINT("执行STOP指令");
            evm->running = false;
            return EVM_SUCCESS;

        // 算术指令
        case OP_ADD:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            result = a + b;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("ADD: %u + %u = %u", b, a, result);
            break;

        case OP_SUB:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            result = b - a;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("SUB: %u - %u = %u", b, a, result);
            break;

        case OP_MUL:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            result = b * a;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("MUL: %u * %u = %u", b, a, result);
            break;

        case OP_DIV:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            if (!safe_divide(b, a, &result)) {
                DEBUG_PRINT("DIV: 除零错误");
                return EVM_ERROR_DIVISION_BY_ZERO;
            }
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("DIV: %u / %u = %u", b, a, result);
            break;

        case OP_MOD:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            if (!safe_modulo(b, a, &result)) {
                DEBUG_PRINT("MOD: 除零错误");
                return EVM_ERROR_DIVISION_BY_ZERO;
            }
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("MOD: %u %% %u = %u", b, a, result);
            break;

        // 比较指令
        case OP_LT:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            result = (b < a) ? 1 : 0;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("LT: %u < %u = %u", b, a, result);
            break;

        case OP_GT:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            result = (b > a) ? 1 : 0;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("GT: %u > %u = %u", b, a, result);
            break;

        case OP_EQ:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            result = (b == a) ? 1 : 0;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("EQ: %u == %u = %u", b, a, result);
            break;

        case OP_ISZERO:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            result = (a == 0) ? 1 : 0;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("ISZERO: %u = %u", a, result);
            break;

        // 位运算指令
        case OP_AND:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            result = b & a;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("AND: %u & %u = %u", b, a, result);
            break;

        case OP_OR:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            result = b | a;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("OR: %u | %u = %u", b, a, result);
            break;

        case OP_XOR:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            result = b ^ a;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("XOR: %u ^ %u = %u", b, a, result);
            break;

        case OP_NOT:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            result = ~a;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("NOT: ~%u = %u", a, result);
            break;

        // 堆栈操作指令
        case OP_POP:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("POP: 弹出值 %u", a);
            break;

        case OP_MLOAD:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = memory_read_word(memory, a, &result);
            if (err != EVM_SUCCESS) return err;
            err = stack_push(stack, result);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("MLOAD: 从偏移%u读取值 %u", a, result);
            break;

        case OP_MSTORE:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            err = memory_write_word(memory, a, b);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("MSTORE: 将值 %u 存储到偏移 %u", b, a);
            break;

        // 控制流指令
        case OP_JUMP:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            if (a >= code_size) {
                DEBUG_PRINT("JUMP: 无效跳转目标 %u", a);
                return EVM_ERROR_INVALID_JUMP;
            }
            if (code[a] != OP_JUMPDEST) {
                DEBUG_PRINT("JUMP: 跳转目标不是JUMPDEST");
                return EVM_ERROR_INVALID_JUMP;
            }
            *pc = a;
            DEBUG_PRINT("JUMP: 跳转到 %u", a);
            break;

        case OP_JUMPI:
            err = stack_pop(stack, &a);
            if (err != EVM_SUCCESS) return err;
            err = stack_pop(stack, &b);
            if (err != EVM_SUCCESS) return err;
            if (b != 0) {  // 条件为真时跳转
                if (a >= code_size) {
                    DEBUG_PRINT("JUMPI: 无效跳转目标 %u", a);
                    return EVM_ERROR_INVALID_JUMP;
                }
                if (code[a] != OP_JUMPDEST) {
                    DEBUG_PRINT("JUMPI: 跳转目标不是JUMPDEST");
                    return EVM_ERROR_INVALID_JUMP;
                }
                *pc = a;
                DEBUG_PRINT("JUMPI: 条件为真，跳转到 %u", a);
            } else {
                (*pc)++;
                DEBUG_PRINT("JUMPI: 条件为假，继续执行");
            }
            break;

        case OP_JUMPDEST:
            (*pc)++;
            DEBUG_PRINT("JUMPDEST: 跳转目标标记");
            break;

        case OP_PC:
            err = stack_push(stack, *pc);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("PC: 推入当前PC %u", *pc - 1);
            break;

        case OP_GAS:
            err = stack_push(stack, evm->gas);
            if (err != EVM_SUCCESS) return err;
            (*pc)++;
            DEBUG_PRINT("GAS: 推入当前Gas %u", evm->gas);
            break;

        default:
            // 处理PUSH指令
            if (opcode >= OP_PUSH1 && opcode <= OP_PUSH32) {
                int byte_count = opcode - OP_PUSH1 + 1;
                if (*pc + byte_count >= code_size) {
                    DEBUG_PRINT("PUSH: 代码超出范围");
                    return EVM_ERROR_INVALID_OPCODE;
                }

                result = 0;
                for (int i = 0; i < byte_count; i++) {
                    result = (result << 8) | code[*pc + 1 + i];
                }

                err = stack_push(stack, result);
                if (err != EVM_SUCCESS) return err;

                *pc += 1 + byte_count;
                DEBUG_PRINT("PUSH%d: 推入值 %u", byte_count, result);
                break;
            }

            // 处理DUP指令
            if (opcode >= OP_DUP1 && opcode <= OP_DUP16) {
                int depth = opcode - OP_DUP1 + 1;
                err = stack_peek(stack, depth - 1, &result);
                if (err != EVM_SUCCESS) return err;
                err = stack_push(stack, result);
                if (err != EVM_SUCCESS) return err;
                (*pc)++;
                DEBUG_PRINT("DUP%d: 复制位置 %d 的值 %u", depth, depth - 1, result);
                break;
            }

            // 处理SWAP指令
            if (opcode >= OP_SWAP1 && opcode <= OP_SWAP16) {
                int depth = opcode - OP_SWAP1 + 1;
                word top_val, swap_val;

                err = stack_peek(stack, 0, &top_val);
                if (err != EVM_SUCCESS) return err;
                err = stack_peek(stack, depth, &swap_val);
                if (err != EVM_SUCCESS) return err;

                // 直接修改堆栈数据（注意：这里为了简化直接访问内部数据）
                stack->data[stack->top] = swap_val;
                stack->data[stack->top - depth] = top_val;

                (*pc)++;
                DEBUG_PRINT("SWAP%d: 交换栈顶与位置 %d 的值", depth, depth);
                break;
            }

            DEBUG_PRINT("未实现的指令: 0x%02x (%s)", opcode, opcode_to_name(opcode));
            return EVM_ERROR_INVALID_OPCODE;
    }

    return EVM_SUCCESS;
}

// EVM初始化
evm_error_t evm_init(evm_t *evm, const byte *code, dword code_size, dword gas_limit) {
    if (!evm || !code || code_size == 0) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    // 初始化堆栈
    evm_error_t result = stack_init(&evm->stack);
    if (result != EVM_SUCCESS) {
        return result;
    }

    // 初始化内存
    result = memory_init(&evm->memory);
    if (result != EVM_SUCCESS) {
        return result;
    }

    // 复制代码
    evm->code = malloc(code_size);
    if (!evm->code) {
        memory_free(&evm->memory);
        return EVM_ERROR_OUT_OF_MEMORY;
    }
    memcpy(evm->code, code, code_size);

    // 初始化其他字段
    evm->code_size = code_size;
    evm->pc = 0;
    evm->gas = gas_limit;
    evm->status = EVM_SUCCESS;
    evm->running = false;

    DEBUG_PRINT("EVM初始化完成: 代码大小=%u, Gas限制=%u", code_size, gas_limit);
    return EVM_SUCCESS;
}

// 释放EVM资源
evm_error_t evm_free(evm_t *evm) {
    if (!evm) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    if (evm->code) {
        free(evm->code);
        evm->code = NULL;
    }

    memory_free(&evm->memory);

    evm->code_size = 0;
    evm->pc = 0;
    evm->gas = 0;
    evm->status = EVM_SUCCESS;
    evm->running = false;

    DEBUG_PRINT("EVM资源释放完成");
    return EVM_SUCCESS;
}

// 重置EVM状态
evm_error_t evm_reset(evm_t *evm) {
    if (!evm) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    // 重新初始化堆栈
    stack_init(&evm->stack);

    // 重置内存（保持分配）
    if (evm->memory.data) {
        memset(evm->memory.data, 0, evm->memory.allocated);
        evm->memory.size = 0;
    }

    // 重置执行状态
    evm->pc = 0;
    evm->status = EVM_SUCCESS;
    evm->running = false;

    DEBUG_PRINT("EVM状态重置完成");
    return EVM_SUCCESS;
}

// 执行一条指令
evm_error_t evm_step(evm_t *evm) {
    if (!evm || !evm->code || evm->pc >= evm->code_size) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    if (!evm->running) {
        evm->running = true;
        evm->status = EVM_SUCCESS;
    }

    // 检查是否还有足够的gas
    if (evm->gas <= 0) {
        evm->status = EVM_ERROR_OUT_OF_GAS;
        evm->running = false;
        DEBUG_PRINT("Gas耗尽，执行停止");
        return EVM_ERROR_OUT_OF_GAS;
    }

    // 获取当前操作码
    opcode_t opcode = (opcode_t)evm->code[evm->pc];
    DEBUG_PRINT("执行指令: 0x%02x (%s) at PC=%u", opcode, opcode_to_name(opcode), evm->pc);

    // 检查操作码是否有效
    if (!is_valid_opcode(opcode)) {
        evm->status = EVM_ERROR_INVALID_OPCODE;
        evm->running = false;
        DEBUG_PRINT("无效操作码: 0x%02x", opcode);
        return EVM_ERROR_INVALID_OPCODE;
    }

    // 获取指令信息
    const instruction_info_t *info = get_instruction_info(opcode);
    if (!info) {
        evm->status = EVM_ERROR_INVALID_OPCODE;
        evm->running = false;
        return EVM_ERROR_INVALID_OPCODE;
    }

    // 检查gas是否足够
    if (evm->gas < info->gas_cost) {
        evm->status = EVM_ERROR_OUT_OF_GAS;
        evm->running = false;
        DEBUG_PRINT("Gas不足: 需要=%u, 剩余=%u", info->gas_cost, evm->gas);
        return EVM_ERROR_OUT_OF_GAS;
    }

    // 检查堆栈是否有足够的空间
    if (stack_size(&evm->stack) < info->stack_in) {
        evm->status = EVM_ERROR_STACK_UNDERFLOW;
        evm->running = false;
        DEBUG_PRINT("堆栈下溢: 需要=%d, 当前=%d", info->stack_in, stack_size(&evm->stack));
        return EVM_ERROR_STACK_UNDERFLOW;
    }

    if (stack_size(&evm->stack) + info->stack_out > MAX_STACK_SIZE) {
        evm->status = EVM_ERROR_STACK_OVERFLOW;
        evm->running = false;
        DEBUG_PRINT("堆栈上溢: 当前=%d, 将达到=%d", stack_size(&evm->stack),
                   stack_size(&evm->stack) + info->stack_out);
        return EVM_ERROR_STACK_OVERFLOW;
    }

    // 执行指令
    evm_error_t result = execute_instruction(evm, opcode);

    // 扣除gas
    if (result == EVM_SUCCESS) {
        evm->gas -= info->gas_cost;
    } else {
        evm->status = result;
        evm->running = false;
        DEBUG_PRINT("指令执行失败: 0x%02x (%s), 错误=%d", opcode, opcode_to_name(opcode), result);
    }

    return result;
}

// 运行EVM直到停止
evm_error_t evm_run(evm_t *evm) {
    if (!evm) {
        return EVM_ERROR_INVALID_OPCODE;
    }

    evm->running = true;
    evm->status = EVM_SUCCESS;

    while (evm->running && evm->pc < evm->code_size && evm->gas > 0) {
        evm_error_t result = evm_step(evm);
        if (result != EVM_SUCCESS) {
            DEBUG_PRINT("EVM执行中断: 错误=%d", result);
            break;
        }
    }

    if (evm->gas <= 0) {
        evm->status = EVM_ERROR_OUT_OF_GAS;
        DEBUG_PRINT("EVM运行结束: Gas耗尽");
    } else if (evm->pc >= evm->code_size) {
        DEBUG_PRINT("EVM运行结束: 代码执行完毕");
    } else {
        DEBUG_PRINT("EVM运行结束: 状态=%d", evm->status);
    }

    evm->running = false;
    return evm->status;
}

// 状态查询函数
dword evm_get_pc(const evm_t *evm) {
    return evm ? evm->pc : 0;
}

dword evm_get_gas(const evm_t *evm) {
    return evm ? evm->gas : 0;
}

evm_error_t evm_get_status(const evm_t *evm) {
    return evm ? evm->status : EVM_ERROR_INVALID_OPCODE;
}

const evm_stack_t* evm_get_stack(const evm_t *evm) {
    return evm ? &evm->stack : NULL;
}

const evm_memory_t* evm_get_memory(const evm_t *evm) {
    return evm ? &evm->memory : NULL;
}

// 调试输出函数
void evm_print_state(const evm_t *evm) {
    if (!evm) {
        printf("EVM指针为空！\n");
        return;
    }

    printf("=== EVM执行状态 ===\n");
    printf("PC: %u/%u\n", evm->pc, evm->code_size);
    printf("Gas: %u\n", evm->gas);
    printf("状态: %d\n", evm->status);
    printf("运行中: %s\n", evm->running ? "是" : "否");
    printf("====================\n");
}

void evm_print_stack(const evm_t *evm) {
    if (!evm) {
        printf("EVM指针为空！\n");
        return;
    }
    stack_print(&evm->stack);
}

void evm_print_memory(const evm_t *evm, dword start, dword length) {
    if (!evm) {
        printf("EVM指针为空！\n");
        return;
    }
    memory_print(&evm->memory, start, length);
}