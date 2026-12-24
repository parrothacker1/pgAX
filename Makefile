CXX ?= g++

define cmake_build
	cmake -B build -DCMAKE_CXX_COMPILER=$(CXX)
	cmake --build build -j
endef

all:
	$(call cmake_build)

debug:
	$(call cmake_build)

release:
	$(call cmake_build)

reldebug:
	$(call cmake_build)

clean:
	rm -rf build
