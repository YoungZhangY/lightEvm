# Light EVM-C Makefile
# 老王我亲自写的，质量有保障！

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -O2
INCLUDES = -I./include
LIBS =

# 源文件
SRCDIR = src
SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:.c=.o)

# 测试文件
TESTDIR = test
TEST_SOURCES = $(wildcard $(TESTDIR)/*.c)
TEST_OBJECTS = $(TEST_SOURCES:.c=.o)

# 目标文件
TARGET = light-evm
TEST_TARGET = test_runner

.PHONY: all clean test debug release

all: $(TARGET)

# 主程序构建
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LIBS)

# 编译源文件
%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# 测试构建
test: $(TEST_OBJECTS) $(OBJECTS)
	$(CC) $(TEST_OBJECTS) $(filter-out $(SRCDIR)/main.o, $(OBJECTS)) -o $(TEST_TARGET) $(LIBS)
	./$(TEST_TARGET)

# 运行程序
run: $(TARGET)
	./$(TARGET)

# 调试版本
debug: CFLAGS += -DDEBUG -O0
debug: clean $(TARGET)

# 发布版本
release: CFLAGS += -DNDEBUG -O3
release: clean $(TARGET)

# 清理
clean:
	rm -f $(OBJECTS) $(TEST_OBJECTS) $(TARGET) $(TEST_TARGET)

# 安装（可选）
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# 帮助信息
help:
	@echo "老王牌EVM解释器构建系统："
	@echo "  make        - 构建主程序"
	@echo "  make test   - 构建并运行测试"
	@echo "  make run    - 构建并运行程序"
	@echo "  make debug  - 构建调试版本"
	@echo "  make release - 构建发布版本"
	@echo "  make clean  - 清理构建文件"
	@echo "  make install - 安装到系统"