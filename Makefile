#global flags and compiler
CC := g++
CFLAGS := -Wall -Wextra -g -std=c++17 -MMD -MP

#file directories

BUILD_DIR := ./build
OBJ_DIR := ./build/objs
DEP_DIR := ./build/deps
SRC_DIR := ./src
INC_DIR := ./include

TARGET := $(BUILD_DIR)/textedit

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))
DEPS := $(patsubst $(OBJ_DIR)/%.o, $(DEP_DIR)/%.d, $(OBJS))

-include $(DEPS)

#rules

all: $(TARGET)

$(TARGET): $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJS): $(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR) $(DEP_DIR)
	$(CC) $(CFLAGS) -c -MF $(DEP_DIR)/$*.d -o $@ $<

$(BUILD_DIR):
	mkdir -p $@

$(OBJ_DIR):
	mkdir -p $@

$(DEP_DIR):
	mkdir -p $@

.PHONY: clean

clean:
	rm -rf $(TARGET) $(OBJS) $(DEPS)
