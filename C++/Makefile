CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic
CPPFLAGS += -Iheaders
BUILD ?= build
SOURCES := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
HEADERS := $(wildcard headers/*.h)
OBJECTS := $(patsubst src/%.cpp,$(BUILD)/%.o,$(SOURCES))
TESTS := $(BUILD)/boost_test $(BUILD)/google_test $(BUILD)/catch_test
CATCH_LIBS := $(shell echo "#include <catch2/catch_test_macros.hpp>" | $(CXX) -E -x c++ - >/dev/null 2>&1 && echo -lCatch2Main -lCatch2)

.PHONY: all test boost google catch benchmark lint coverage html clean
all: $(BUILD)/dbms

$(BUILD):
	mkdir -p $@

$(BUILD)/%.o: src/%.cpp $(HEADERS) | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD)/dbms: src/main.cpp $(OBJECTS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

$(BUILD)/boost_test: tests/boost_test.cpp $(OBJECTS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -l:libboost_unit_test_framework.a -pthread -o $@

$(BUILD)/google_test: tests/google_test.cpp $(OBJECTS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -lgtest_main -lgtest -pthread -o $@

$(BUILD)/catch_test: tests/catch_test.cpp $(OBJECTS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ $(CATCH_LIBS) -pthread -o $@

boost google catch: %: $(BUILD)/%_test
	./$<

test: $(TESTS)
	./$(BUILD)/boost_test
	./$(BUILD)/google_test
	./$(BUILD)/catch_test

benchmark: $(BUILD)/benchmark
	./$<

$(BUILD)/benchmark: benchmarks/benchmark.cpp $(SOURCES) $(HEADERS) | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -O2 $< $(SOURCES) -o $@

coverage:
	rm -rf build/coverage coverage_report
	mkdir -p coverage_report
	$(MAKE) BUILD=build/coverage CXXFLAGS="$(CXXFLAGS) -O0 -g --coverage" test
	lcov --capture --directory build/coverage \
		--ignore-errors inconsistent,inconsistent \
		--rc geninfo_unexecuted_blocks=1 \
		--include "$(CURDIR)/src/*.cpp" \
		--exclude "$(CURDIR)/src/serialization.cpp" \
		--output-file coverage_report/project.info
	genhtml coverage_report/project.info --output-directory coverage_report
	lcov --summary coverage_report/project.info

html:
	xdg-open coverage_report/index.html

lint:
	cppcheck $(shell cppcheck --help | grep -q -- --check-level && echo --check-level=exhaustive) --std=c++17 --enable=warning,style,performance,portability --error-exitcode=1 --suppress=missingIncludeSystem --suppress=useStlAlgorithm -Iheaders src benchmarks

clean:
	rm -rf build coverage_report
