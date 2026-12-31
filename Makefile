# tab here: [	]

# ------------------- files -------------------
SRC_FILES       := $(shell find src -name "*.c")
OBJ_FILES       := $(addprefix out/, $(SRC_FILES:.c=.o))

MOCK_FILES      := $(wildcard test/mock/*.c)
MOCKED          := $(filter $(addprefix %/,$(notdir $(MOCK_FILES))),$(SRC_FILES))

TEST_SRC_FILES  := $(filter-out $(MOCKED),$(SRC_FILES)) $(MOCK_FILES)
TEST_SRC_FILES  += $(shell find test -name "*.c" ! -path "*/mock/*")
TEST_OBJ_FILES  := $(addprefix out/, $(TEST_SRC_FILES:.c=.o))


# ------------------- compiler -------------------
GCC_INCLUDE := -I./src/
GCC_FLAGS   := -std=gnu11 -Wall -Wextra -Werror -Wshadow -Wpedantic 
GCC_FLAGS   += -Wnull-dereference -Wunused -Wconversion -Wno-pointer-sign
LD_FLAGS    := -lpthread -lm -lrt -ldl -lxcb -lEGL -lGL

ifeq ($(debug), 1)
	GCC_FLAGS  += -g -O0 -fprofile-arcs -ftest-coverage
	LD_FLAGS   += -lgcov --coverage
else
	GCC_FLAGS  += -O2
endif


# ------------------- targets -------------------
.PHONY: clean vl tvl


# ------------------- targets: vl -------------------
vl: $(OBJ_FILES)
	$(CC) $(GCCFLAGS) $(OBJ_FILES) -o ./out/$@ $(LD_FLAGS)


# ------------------- targets: test -------------------
tvl: GCC_INCLUDE += -I./test
tvl: $(TEST_OBJ_FILES)
	$(CC) $(GCCFLAGS) $(TEST_OBJ_FILES) -o ./out/$@ $(LD_FLAGS)


# ------------------- targets: obj files -------------------
out/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(GCC_FLAGS) $(GCC_INCLUDE) -c $< -o $@


# ------------------- targets: clean -------------------
clean:
	@rm -rf out/*
