CXX ?= g++
SOURCES = $(shell find . -name build -prune -o \( -name '*.cpp' -o -name '*.hpp' \) -print)

define cmake_build
	@cmake -B build -DCMAKE_CXX_COMPILER=$(CXX) -DCMAKE_BUILD_TYPE=$(1) -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cmake --build build -j
endef

.PHONY: all debug release reldebug test format format-check tidy clean

all: debug

debug:
	$(call cmake_build,Debug)

release:
	$(call cmake_build,Release)

reldebug:
	$(call cmake_build,RelWithDebInfo)

test: debug
	ctest --test-dir build --output-on-failure

format:
	@clang-format -i $(SOURCES)

format-check:
	@clang-format --dry-run --Werror $(SOURCES)

tidy: debug
	@run-clang-tidy -p build -quiet '$(CURDIR)/'

clean:
	@rm -rf build
