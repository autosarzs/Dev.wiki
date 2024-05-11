# Define variables
CMOCK_DIR := /home/abnaby/desktop/autosarz/Dev/tools/frameworks/CMock
CMOCK_SCRIPT := $(CMOCK_DIR)/lib/cmock.rb
INCLUDE_DIRS := \
    -I$(CMOCK_DIR)/src \
    -I$(CMOCK_DIR)/vendor/unity/src \
    -I$(CMOCK_DIR)/vendor/unity/extras/fixture/src \
    -I$(CMOCK_DIR)/vendor/unity/extras/memory/src \
    -I. \
    -I./mocks

# Define source files
SRC := \
    $(CMOCK_DIR)/src/cmock.c \
    $(CMOCK_DIR)/vendor/unity/src/unity.c \
    $(CMOCK_DIR)/vendor/unity/extras/fixture/src/unity_fixture.c \
    $(CMOCK_DIR)/vendor/unity/extras/memory/src/unity_memory.c \
    ./unit/test_main.c \
    ./unit/test_runner.c \
    ./unit/test_sum_swc.c \
	./sum.c

# Define output executable
OUTPUT := test_sum

# Define build target
test: 
	@ruby $(CMOCK_SCRIPT) Det.h 
	@gcc $(INCLUDE_DIRS) $(SRC) -o $(OUTPUT)
	@./$(OUTPUT) -v
