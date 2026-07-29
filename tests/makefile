# Unit tests for the dependency-free helper modules of VASPMATE.
#
#   make -C tests          # build and run the tests
#   make -C tests coverage # run the tests and print a gcov line-coverage report
#
CC := g++
FFTW_INCLUDE ?= /usr/include
FLAGS := -O0 -g -std=c++11 -I../include -I../spglib -I../ -I$(FFTW_INCLUDE)

TESTED_SRC := ../src/tools.cpp ../src/stringops.cpp ../src/Binomial.cpp
TEST_SRC := test_main.cpp test_tools.cpp test_stringops.cpp test_binomial.cpp
BIN := run_tests

.PHONY: test coverage clean

test: $(BIN)
	./$(BIN)

$(BIN): $(TESTED_SRC) $(TEST_SRC) test_framework.h
	$(CC) -o $@ $(TESTED_SRC) $(TEST_SRC) $(FLAGS) $(COVFLAGS)

coverage:
	$(MAKE) clean
	$(MAKE) test COVFLAGS="--coverage"
	gcov -n -o . $(BIN)-tools.gcno $(BIN)-stringops.gcno $(BIN)-Binomial.gcno

clean:
	@rm -rf $(BIN) *.gcno *.gcda *.gcov
