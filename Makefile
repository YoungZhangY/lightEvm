# 老王牌EVM解释器 - 专业Makefile
# 作者：老王（专门写高质量代码的暴躁程序员）

# 编译器和选项
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I./include
LDFLAGS =

# 目录定义
SRC_DIR = src
INC_DIR = include
TEST_DIR = test
BUILD_DIR = build
BIN_DIR = bin

# 源文件
SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/evm.c \
       $(SRC_DIR)/stack.c \
       $(SRC_DIR)/memory.c \
       $(SRC_DIR)/instructions.c

# 目标文件（放在build目录）
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

# 测试源文件
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)
# 测试对象文件
TEST_OBJS = $(patsubst $(TEST_DIR)/%.c,$(BUILD_DIR)/test_%.o,$(TEST_SRCS))

# 目标可执行文件
TARGET = $(BIN_DIR)/light-evm
TEST_TARGET = $(BIN_DIR)/test_runner

# 默认目标
.PHONY: all
all: $(TARGET)

# 创建必要的目录
$(BUILD_DIR) $(BIN_DIR):
	@mkdir -p $@

# 编译主程序
$(TARGET): $(OBJS) | $(BIN_DIR)
	@echo "🔗 链接: $@"
	@$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "✅ 编译成功: $@"

# 编译源文件到build目录
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@echo "🔨 编译: $<"
	@$(CC) $(CFLAGS) -c $< -o $@

# 编译测试文件
$(BUILD_DIR)/test_%.o: $(TEST_DIR)/%.c | $(BUILD_DIR)
	@echo "🔨 编译测试: $<"
	@$(CC) $(CFLAGS) -c $< -o $@

# 编译test_main.c
$(BUILD_DIR)/test_main.o: $(TEST_DIR)/test_main.c | $(BUILD_DIR)
	@echo "🔨 编译测试主入口: $<"
	@$(CC) $(CFLAGS) -c $< -o $@

# 编译测试程序（排除main.c）
$(TEST_TARGET): $(filter-out $(BUILD_DIR)/main.o,$(OBJS)) $(TEST_OBJS) | $(BIN_DIR)
	@echo "🔗 链接测试: $@"
	@$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "✅ 测试程序编译成功"

# 运行测试
.PHONY: test
test: $(TEST_TARGET)
	@echo ""
	@echo "=================================="
	@echo "🧪 开始运行单元测试..."
	@echo "=================================="
	@$(TEST_TARGET)
	@echo ""
	@echo "✅ 所有测试完成！"
	@echo "=================================="

# 调试版本（启用DEBUG宏）
.PHONY: debug
debug: CFLAGS += -DDEBUG -g -O0
debug: clean $(TARGET)
	@echo "🐛 调试版本编译完成（已启用DEBUG和-g）"

# 发布版本（优化）
.PHONY: release
release: CFLAGS += -O2 -DNDEBUG
release: clean $(TARGET)
	@echo "🚀 发布版本编译完成（已启用-O2优化）"

# 代码统计
.PHONY: stats
stats:
	@echo "📊 代码统计："
	@echo "=================================="
	@echo "源文件："
	@wc -l $(SRC_DIR)/*.c $(INC_DIR)/*.h 2>/dev/null || echo "  暂无文件"
	@echo ""
	@echo "测试文件："
	@wc -l $(TEST_DIR)/*.c 2>/dev/null || echo "  暂无文件"
	@echo "=================================="

# 清理构建文件
.PHONY: clean
clean:
	@echo "🧹 清理构建文件..."
	@rm -rf $(BUILD_DIR) $(BIN_DIR)
	@echo "✅ 清理完成"

# 清理并重新编译
.PHONY: rebuild
rebuild: clean all

# 运行主程序
.PHONY: run
run: $(TARGET)
	@echo "🚀 运行主程序..."
	@$(TARGET)

# 安装（可选）
.PHONY: install
install: $(TARGET)
	@echo "📦 安装到 /usr/local/bin（需要sudo权限）"
	@sudo cp $(TARGET) /usr/local/bin/light-evm
	@echo "✅ 安装完成，运行 'light-evm' 即可使用"

# 卸载
.PHONY: uninstall
uninstall:
	@echo "🗑️  卸载 /usr/local/bin/light-evm（需要sudo权限）"
	@sudo rm -f /usr/local/bin/light-evm
	@echo "✅ 卸载完成"

# 帮助信息
.PHONY: help
help:
	@echo "老王牌EVM解释器 - Makefile帮助"
	@echo "=================================="
	@echo "可用目标："
	@echo "  make (或 make all)  - 编译主程序"
	@echo "  make test            - 编译并运行单元测试"
	@echo "  make run             - 编译并运行主程序"
	@echo "  make debug           - 编译调试版本（启用DEBUG和-g）"
	@echo "  make release         - 编译发布版本（启用-O2优化）"
	@echo "  make clean           - 清理构建文件"
	@echo "  make rebuild         - 清理并重新编译"
	@echo "  make stats           - 显示代码统计信息"
	@echo "  make install         - 安装到系统（需要sudo）"
	@echo "  make uninstall       - 从系统卸载（需要sudo）"
	@echo "  make help            - 显示此帮助信息"
	@echo "=================================="