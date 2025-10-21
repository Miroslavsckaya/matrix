CC=gcc
CFLAGS=-Wall -Wextra -Werror -std=c11
GCOV_FLAGS=--coverage
SANITIZER_FLAGS=-fsanitize=address
LIBS=-lm
EXTRA_FLAGS=

PROJECT=matrix
LIBRARY=$(PROJECT).a

TEST_LIBS=$(shell pkg-config --cflags --libs check)

SRC_DIR=.
SRC=$(wildcard $(SRC_DIR)/*.c) 
OBJ=$(SRC:.c=.o)

TEST_DIR=tests
TEST_SRC=$(wildcard $(TEST_DIR)/*.c) 
TEST_OBJS=$(TEST_SRC:.c=.o)
TEST_EXEC=./test_exec

REPORT_DIR=./gcov_report
CLANG_CONFIG="{BasedOnStyle: Google}"

ifeq ($(MAKECMDGOALS),gcov_report)
    EXTRA_FLAGS+=$(GCOV_FLAGS)
endif

ifeq ($(MAKECMDGOALS),test)
    EXTRA_FLAGS+=$(SANITIZER_FLAGS)
endif

.PHONY: all test test_no_asan gcov_report stylecheck style memcheck clean rebuild

all: $(LIBRARY)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) $(EXTRA_FLAGS) -c $< -o $@

$(TEST_DIR)/%.o: $(TEST_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBRARY): $(OBJ)
	ar -rcs $@ $^
	ranlib $@
	
test: $(TEST_OBJS) $(LIBRARY)
	$(CC) $(CFLAGS) $^ $(TEST_LIBS) $(EXTRA_FLAGS) $(LIBS) -o $(TEST_EXEC)
	$(TEST_EXEC)

test_no_asan: clean test

gcov_report: clean test
	mkdir -p $(REPORT_DIR)
	gcov $(SRC_DIR)/*.gcda
	lcov -t $(PROJECT) -o $(REPORT_DIR)/$(PROJECT).info -c -d . \
	   --rc lcov_branch_coverage=1
	genhtml -o $(REPORT_DIR)/report $(REPORT_DIR)/$(PROJECT).info \
	   --title "ДЕТАЛЬНЫЙ ОТЧЁТ: $(PROJECT)" \
	   --branch-coverage \
	   --legend
	@echo "Coverage report generated at $(REPORT_DIR)/report/index.html"
	@xdg-open $(REPORT_DIR)/report/index.html

stylecheck: 
	clang-format -style=$(CLANG_CONFIG) -n *.c *.h $(TEST_DIR)/*.c $(TEST_DIR)/*.h

style:
	clang-format -style=$(CLANG_CONFIG) -i *.c *.h $(TEST_DIR)/*.c $(TEST_DIR)/*.h

memcheck: clean test
	valgrind --leak-check=full --track-origins=yes -q $(TEST_EXEC)

clean:
	rm -rf *.o $(TEST_DIR)/*.o *.a *.gcno *.gcda *.gcov $(TEST_EXEC) $(REPORT_DIR)

rebuild: clean all
	
