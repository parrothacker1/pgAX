CXX ?= g++
SOURCES = $(shell find src libs -name '*.cpp' -o -name '*.hpp')

define cmake_build
	@cmake -B build -DCMAKE_CXX_COMPILER=$(CXX) -DCMAKE_BUILD_TYPE=$(1) -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cmake --build build -j
endef

.PHONY: all debug release reldebug clean format format-check tidy

all: debug

debug:
	$(call cmake_build,Debug)

release:
	$(call cmake_build,Release)

reldebug:
	$(call cmake_build,RelWithDebInfo)

format:
	@clang-format -i $(SOURCES)
	@echo "Formatting $(SOURCES)"

format-check:
	@clang-format --dry-run --Werror $(SOURCES)

tidy:
	$(call cmake_build,Debug)
	@run-clang-tidy -p build -quiet

clean:
	@rm -rf build
