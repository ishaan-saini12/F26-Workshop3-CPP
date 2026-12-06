CXX ?= g++
N ?= 512
REPS ?= 3
BLOCK ?= 64

OPT := -std=c++17 -Wall -O3 -march=native
SCALAR := $(OPT) -fno-tree-vectorize -fno-loop-interchange
SIMD := $(OPT) -fno-loop-interchange

ifeq ($(SOL),1)
BUILD := build/solutions
SRC := solutions/
else
BUILD := build
SRC :=
endif

.PHONY: all test bench test-ex1 bench-ex1 test-ex2 bench-ex2 test-ex3 bench-ex3 test-solutions bench-solutions clean

all: $(BUILD)/matmul_O3 $(BUILD)/ex1 $(BUILD)/ex2 $(BUILD)/ex3_$(BLOCK)

$(BUILD):
	mkdir -p $@

$(BUILD)/matmul_O0: main.cpp | $(BUILD)
	$(CXX) -std=c++17 -Wall -O0 $< -o $@

$(BUILD)/matmul_O3: main.cpp | $(BUILD)
	$(CXX) $(OPT) $< -o $@

$(BUILD)/ex1: main.cpp $(SRC)exercise1.cpp | $(BUILD)
	$(CXX) $(SCALAR) -DEX1 $^ -o $@

$(BUILD)/ex2_scalar.o: $(SRC)exercise2.cpp | $(BUILD)
	$(CXX) $(SCALAR) -Dmatmul_ex2=matmul_ex2_scalar -c $< -o $@

$(BUILD)/ex2_simd.o: $(SRC)exercise2.cpp | $(BUILD)
	$(CXX) $(SIMD) -Dmatmul_ex2=matmul_ex2_simd -fopt-info-vec-optimized -c $< -o $@

$(BUILD)/ex2: main.cpp $(BUILD)/ex2_scalar.o $(BUILD)/ex2_simd.o | $(BUILD)
	$(CXX) $(OPT) -DEX2 $^ -o $@

$(BUILD)/ex3_$(BLOCK): main.cpp $(SRC)exercise3.cpp solutions/exercise2.cpp | $(BUILD)
	$(CXX) $(SIMD) -DEX3 -DBLOCK_SIZE=$(BLOCK) $^ -o $@

test: $(BUILD)/matmul_O3
	./$(BUILD)/matmul_O3 --test

bench: $(BUILD)/matmul_O0 $(BUILD)/matmul_O3
	@echo "=== -O0 ==="
	./$(BUILD)/matmul_O0 $(N) $(REPS)
	@echo "=== -O3 -march=native ==="
	./$(BUILD)/matmul_O3 $(N) $(REPS)

test-ex1: $(BUILD)/ex1
	./$(BUILD)/ex1 --test

bench-ex1: $(BUILD)/ex1
	./$(BUILD)/ex1 $(N) $(REPS)

test-ex2: $(BUILD)/ex2
	./$(BUILD)/ex2 --test

bench-ex2: $(BUILD)/ex2
	./$(BUILD)/ex2 $(N) $(REPS)

test-ex3: $(BUILD)/ex3_$(BLOCK)
	./$(BUILD)/ex3_$(BLOCK) --test

bench-ex3: $(BUILD)/ex3_$(BLOCK)
	./$(BUILD)/ex3_$(BLOCK) $(N) $(REPS)

test-solutions:
	$(MAKE) SOL=1 test-ex1 test-ex2 test-ex3

bench-solutions:
	$(MAKE) SOL=1 bench-ex1 bench-ex2 bench-ex3

clean:
	rm -rf build
