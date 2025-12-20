# === Путь к проекту (относительно текущей директории) ===
# Можно указать свой путь, например SRC_DIR = ./src
SRC_DIR := ./source/tests
BUILD_DIR := ./build
TARGET := app

INCLUDES := -Isource

INCLUDES += -Isource/products
INCLUDES += -Isource/custom_types
INCLUDES += -Isource/makers
INCLUDES += -Isource/comands
INCLUDES += -Isource/registrator
INCLUDES += -Isource/producer
INCLUDES += -Isource/tokenizer
INCLUDES += -Isource/parser
INCLUDES += -Isource/configs
INCLUDES += -Isource/presentation
INCLUDES += -Isource/history
INCLUDES += -Isource/application

# === Компилятор и флаги ===
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2



# === Автоматическое нахождение всех .cpp файлов ===
SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRCS))

# === Основное правило сборки ===
$(BUILD_DIR)/$(TARGET): $(OBJS)
	@echo "Linking..."
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(BUILD_DIR)/$(TARGET)
	@echo "Build complete → $(BUILD_DIR)/$(TARGET)"

# === Правило компиляции каждого .cpp ===
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	@echo "Compiling $< ..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@



# === Дополнительные цели ===
.PHONY: clean run

clean:
	@echo "Cleaning..."
	rm -rf $(BUILD_DIR)/*

run: $(BUILD_DIR)/$(TARGET)
	@echo "Running..."
	./$(BUILD_DIR)/$(TARGET)
