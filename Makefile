CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g -MMD -MP
CPPFLAGS := -Iinclude -Ilibs
JSON := libs/nlohmann/json.hpp
COMMON := $(patsubst %.cpp,build/%.o,$(wildcard src/core/*.cpp src/utils/*.cpp))
MAIN := build/src/main.o
TEST := build/tests/integration/test_workflow.o

.PHONY: all deps run test clean memcheck
all: build/bin/main
deps: $(JSON)

$(JSON):
	@mkdir -p $(@D)
	curl -fsSL https://raw.githubusercontent.com/nlohmann/json/v3.11.3/single_include/nlohmann/json.hpp -o $@.tmp
	echo "9bea4c8066ef4a1c206b2be5a36302f8926f7fdc6087af5d20b417d0cf103ea6  $@.tmp" | shasum -a 256 -c -
	mv $@.tmp $@

build/src/utils/DataLoader.o: $(JSON)
build/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/bin/main: $(COMMON) $(MAIN)
build/bin/tests: $(COMMON) $(TEST)
build/bin/main build/bin/tests:
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) $^ -o $@

run: all
	./build/bin/main
test: build/bin/tests
	./build/bin/tests
memcheck: all
	valgrind --leak-check=full --error-exitcode=1 ./build/bin/main
clean:
	rm -rf build

-include $(COMMON:.o=.d) $(MAIN:.o=.d) $(TEST:.o=.d)
