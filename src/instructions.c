#include "instructions.h"

// 辅助函数：从EVM结构中获取堆栈和内存的宏
#define GET_STACK(evm) (&((evm)->stack))
#define GET_MEMORY(evm) (&((evm)->memory))
#define GET_CODE(evm) ((evm)->code)
#define GET_CODE_SIZE(evm) ((evm)->code_size)
#define GET_PC(evm) ((evm)->pc)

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

// 获取PUSH指令的字节数
int get_push_byte_count(opcode_t opcode) {
    if (opcode >= OP_PUSH1 && opcode <= OP_PUSH32) {
        return opcode - OP_PUSH1 + 1;
    }
    return 0;
}

// 获取DUP指令的深度
int get_dup_depth(opcode_t opcode) {
    if (opcode >= OP_DUP1 && opcode <= OP_DUP16) {
        return opcode - OP_DUP1 + 1;
    }
    return 0;
}

// 获取SWAP指令的深度
int get_swap_depth(opcode_t opcode) {
    if (opcode >= OP_SWAP1 && opcode <= OP_SWAP16) {
        return opcode - OP_SWAP1 + 1;
    }
    return 0;
}

// 操作码转名称
const char* opcode_to_name(opcode_t opcode) {
    static const char* opcode_names[] = {
        [OP_STOP] = "STOP",
        [OP_ADD] = "ADD",
        [OP_MUL] = "MUL",
        [OP_SUB] = "SUB",
        [OP_DIV] = "DIV",
        [OP_SDIV] = "SDIV",
        [OP_MOD] = "MOD",
        [OP_SMOD] = "SMOD",
        [OP_ADDMOD] = "ADDMOD",
        [OP_MULMOD] = "MULMOD",
        [OP_EXP] = "EXP",
        [OP_SIGNEXTEND] = "SIGNEXTEND",
        [OP_LT] = "LT",
        [OP_GT] = "GT",
        [OP_SLT] = "SLT",
        [OP_SGT] = "SGT",
        [OP_EQ] = "EQ",
        [OP_ISZERO] = "ISZERO",
        [OP_AND] = "AND",
        [OP_OR] = "OR",
        [OP_XOR] = "XOR",
        [OP_NOT] = "NOT",
        [OP_BYTE] = "BYTE",
        [OP_SHL] = "SHL",
        [OP_SHR] = "SHR",
        [OP_SAR] = "SAR",
        [OP_POP] = "POP",
        [OP_MLOAD] = "MLOAD",
        [OP_MSTORE] = "MSTORE",
        [OP_MSTORE8] = "MSTORE8",
        [OP_PUSH1] = "PUSH1",
        [OP_PUSH2] = "PUSH2",
        [OP_PUSH3] = "PUSH3",
        [OP_PUSH4] = "PUSH4",
        [OP_PUSH5] = "PUSH5",
        [OP_PUSH6] = "PUSH6",
        [OP_PUSH7] = "PUSH7",
        [OP_PUSH8] = "PUSH8",
        [OP_PUSH9] = "PUSH9",
        [OP_PUSH10] = "PUSH10",
        [OP_PUSH11] = "PUSH11",
        [OP_PUSH12] = "PUSH12",
        [OP_PUSH13] = "PUSH13",
        [OP_PUSH14] = "PUSH14",
        [OP_PUSH15] = "PUSH15",
        [OP_PUSH16] = "PUSH16",
        [OP_PUSH17] = "PUSH17",
        [OP_PUSH18] = "PUSH18",
        [OP_PUSH19] = "PUSH19",
        [OP_PUSH20] = "PUSH20",
        [OP_PUSH21] = "PUSH21",
        [OP_PUSH22] = "PUSH22",
        [OP_PUSH23] = "PUSH23",
        [OP_PUSH24] = "PUSH24",
        [OP_PUSH25] = "PUSH25",
        [OP_PUSH26] = "PUSH26",
        [OP_PUSH27] = "PUSH27",
        [OP_PUSH28] = "PUSH28",
        [OP_PUSH29] = "PUSH29",
        [OP_PUSH30] = "PUSH30",
        [OP_PUSH31] = "PUSH31",
        [OP_PUSH32] = "PUSH32",
        [OP_DUP1] = "DUP1",
        [OP_DUP2] = "DUP2",
        [OP_DUP3] = "DUP3",
        [OP_DUP4] = "DUP4",
        [OP_DUP5] = "DUP5",
        [OP_DUP6] = "DUP6",
        [OP_DUP7] = "DUP7",
        [OP_DUP8] = "DUP8",
        [OP_DUP9] = "DUP9",
        [OP_DUP10] = "DUP10",
        [OP_DUP11] = "DUP11",
        [OP_DUP12] = "DUP12",
        [OP_DUP13] = "DUP13",
        [OP_DUP14] = "DUP14",
        [OP_DUP15] = "DUP15",
        [OP_DUP16] = "DUP16",
        [OP_SWAP1] = "SWAP1",
        [OP_SWAP2] = "SWAP2",
        [OP_SWAP3] = "SWAP3",
        [OP_SWAP4] = "SWAP4",
        [OP_SWAP5] = "SWAP5",
        [OP_SWAP6] = "SWAP6",
        [OP_SWAP7] = "SWAP7",
        [OP_SWAP8] = "SWAP8",
        [OP_SWAP9] = "SWAP9",
        [OP_SWAP10] = "SWAP10",
        [OP_SWAP11] = "SWAP11",
        [OP_SWAP12] = "SWAP12",
        [OP_SWAP13] = "SWAP13",
        [OP_SWAP14] = "SWAP14",
        [OP_SWAP15] = "SWAP15",
        [OP_SWAP16] = "SWAP16",
        [OP_JUMP] = "JUMP",
        [OP_JUMPI] = "JUMPI",
        [OP_PC] = "PC",
        [OP_GAS] = "GAS",
        [OP_JUMPDEST] = "JUMPDEST"
    };

    if (is_valid_opcode(opcode)) {
        return opcode_names[opcode];
    }
    return "UNKNOWN";
}

// 获取指令信息
const instruction_info_t* get_instruction_info(opcode_t opcode) {
    static const instruction_info_t instruction_table[] = {
        [OP_STOP]        = {"STOP",        0, 0, 0},
        [OP_ADD]         = {"ADD",         2, 1, 3},
        [OP_MUL]         = {"MUL",         2, 1, 5},
        [OP_SUB]         = {"SUB",         2, 1, 3},
        [OP_DIV]         = {"DIV",         2, 1, 5},
        [OP_SDIV]        = {"SDIV",        2, 1, 5},
        [OP_MOD]         = {"MOD",         2, 1, 5},
        [OP_SMOD]        = {"SMOD",        2, 1, 5},
        [OP_ADDMOD]      = {"ADDMOD",      3, 1, 8},
        [OP_MULMOD]      = {"MULMOD",      3, 1, 8},
        [OP_EXP]         = {"EXP",         2, 1, 10},
        [OP_SIGNEXTEND]  = {"SIGNEXTEND",  2, 1, 5},
        [OP_LT]          = {"LT",          2, 1, 3},
        [OP_GT]          = {"GT",          2, 1, 3},
        [OP_SLT]         = {"SLT",         2, 1, 3},
        [OP_SGT]         = {"SGT",         2, 1, 3},
        [OP_EQ]          = {"EQ",          2, 1, 3},
        [OP_ISZERO]      = {"ISZERO",      1, 1, 3},
        [OP_AND]         = {"AND",         2, 1, 3},
        [OP_OR]          = {"OR",          2, 1, 3},
        [OP_XOR]         = {"XOR",         2, 1, 3},
        [OP_NOT]         = {"NOT",         1, 1, 3},
        [OP_BYTE]        = {"BYTE",        2, 1, 3},
        [OP_SHL]         = {"SHL",         2, 1, 3},
        [OP_SHR]         = {"SHR",         2, 1, 3},
        [OP_SAR]         = {"SAR",         2, 1, 3},
        [OP_POP]         = {"POP",         1, 0, 2},
        [OP_MLOAD]       = {"MLOAD",       1, 1, 3},
        [OP_MSTORE]      = {"MSTORE",      2, 0, 3},
        [OP_MSTORE8]     = {"MSTORE8",     2, 0, 3},
        [OP_PUSH1]       = {"PUSH1",       0, 1, 3},
        [OP_PUSH2]       = {"PUSH2",       0, 1, 3},
        [OP_PUSH3]       = {"PUSH3",       0, 1, 3},
        [OP_PUSH4]       = {"PUSH4",       0, 1, 3},
        [OP_PUSH5]       = {"PUSH5",       0, 1, 3},
        [OP_PUSH6]       = {"PUSH6",       0, 1, 3},
        [OP_PUSH7]       = {"PUSH7",       0, 1, 3},
        [OP_PUSH8]       = {"PUSH8",       0, 1, 3},
        [OP_PUSH9]       = {"PUSH9",       0, 1, 3},
        [OP_PUSH10]      = {"PUSH10",      0, 1, 3},
        [OP_PUSH11]      = {"PUSH11",      0, 1, 3},
        [OP_PUSH12]      = {"PUSH12",      0, 1, 3},
        [OP_PUSH13]      = {"PUSH13",      0, 1, 3},
        [OP_PUSH14]      = {"PUSH14",      0, 1, 3},
        [OP_PUSH15]      = {"PUSH15",      0, 1, 3},
        [OP_PUSH16]      = {"PUSH16",      0, 1, 3},
        [OP_PUSH17]      = {"PUSH17",      0, 1, 3},
        [OP_PUSH18]      = {"PUSH18",      0, 1, 3},
        [OP_PUSH19]      = {"PUSH19",      0, 1, 3},
        [OP_PUSH20]      = {"PUSH20",      0, 1, 3},
        [OP_PUSH21]      = {"PUSH21",      0, 1, 3},
        [OP_PUSH22]      = {"PUSH22",      0, 1, 3},
        [OP_PUSH23]      = {"PUSH23",      0, 1, 3},
        [OP_PUSH24]      = {"PUSH24",      0, 1, 3},
        [OP_PUSH25]      = {"PUSH25",      0, 1, 3},
        [OP_PUSH26]      = {"PUSH26",      0, 1, 3},
        [OP_PUSH27]      = {"PUSH27",      0, 1, 3},
        [OP_PUSH28]      = {"PUSH28",      0, 1, 3},
        [OP_PUSH29]      = {"PUSH29",      0, 1, 3},
        [OP_PUSH30]      = {"PUSH30",      0, 1, 3},
        [OP_PUSH31]      = {"PUSH31",      0, 1, 3},
        [OP_PUSH32]      = {"PUSH32",      0, 1, 3},
        [OP_DUP1]        = {"DUP1",        1, 1, 3},
        [OP_DUP2]        = {"DUP2",        2, 1, 3},
        [OP_DUP3]        = {"DUP3",        3, 1, 3},
        [OP_DUP4]        = {"DUP4",        4, 1, 3},
        [OP_DUP5]        = {"DUP5",        5, 1, 3},
        [OP_DUP6]        = {"DUP6",        6, 1, 3},
        [OP_DUP7]        = {"DUP7",        7, 1, 3},
        [OP_DUP8]        = {"DUP8",        8, 1, 3},
        [OP_DUP9]        = {"DUP9",        9, 1, 3},
        [OP_DUP10]       = {"DUP10",       10, 1, 3},
        [OP_DUP11]       = {"DUP11",       11, 1, 3},
        [OP_DUP12]       = {"DUP12",       12, 1, 3},
        [OP_DUP13]       = {"DUP13",       13, 1, 3},
        [OP_DUP14]       = {"DUP14",       14, 1, 3},
        [OP_DUP15]       = {"DUP15",       15, 1, 3},
        [OP_DUP16]       = {"DUP16",       16, 1, 3},
        [OP_SWAP1]       = {"SWAP1",       2, 2, 3},
        [OP_SWAP2]       = {"SWAP2",       3, 3, 3},
        [OP_SWAP3]       = {"SWAP3",       4, 4, 3},
        [OP_SWAP4]       = {"SWAP4",       5, 5, 3},
        [OP_SWAP5]       = {"SWAP5",       6, 6, 3},
        [OP_SWAP6]       = {"SWAP6",       7, 7, 3},
        [OP_SWAP7]       = {"SWAP7",       8, 8, 3},
        [OP_SWAP8]       = {"SWAP8",       9, 9, 3},
        [OP_SWAP9]       = {"SWAP9",       10, 10, 3},
        [OP_SWAP10]      = {"SWAP10",      11, 11, 3},
        [OP_SWAP11]      = {"SWAP11",      12, 12, 3},
        [OP_SWAP12]      = {"SWAP12",      13, 13, 3},
        [OP_SWAP13]      = {"SWAP13",      14, 14, 3},
        [OP_SWAP14]      = {"SWAP14",      15, 15, 3},
        [OP_SWAP15]      = {"SWAP15",      16, 16, 3},
        [OP_SWAP16]      = {"SWAP16",      17, 17, 3},
        [OP_JUMP]        = {"JUMP",        1, 0, 8},
        [OP_JUMPI]       = {"JUMPI",       2, 0, 10},
        [OP_PC]          = {"PC",          0, 1, 2},
        [OP_GAS]         = {"GAS",         0, 1, 2},
        [OP_JUMPDEST]    = {"JUMPDEST",    0, 0, 1}
    };

    if (is_valid_opcode(opcode)) {
        return &instruction_table[opcode];
    }
    return NULL;
}

// 检查操作码是否有效
bool is_valid_opcode(opcode_t opcode) {
    return (opcode >= OP_STOP && opcode <= OP_JUMPDEST) ||
           (opcode >= OP_PUSH1 && opcode <= OP_PUSH32) ||
           (opcode >= OP_DUP1 && opcode <= OP_DUP16) ||
           (opcode >= OP_SWAP1 && opcode <= OP_SWAP16);
}

