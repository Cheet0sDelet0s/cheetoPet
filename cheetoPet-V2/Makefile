CXX ?= g++

CPPFLAGS := -DPLATFORM_PC $(shell sdl2-config --cflags)
CXXFLAGS := -std=c++20 -Wall -Wextra -pedantic
LDFLAGS :=
LDLIBS := $(shell sdl2-config --libs)

TARGET := cheetoPet-V2
SOURCES := $(shell find . -type f -name '*.cpp' -not -path './disabled/*' | LC_ALL=C sort | sed 's|^\./||')
OBJECTS := $(SOURCES:%.cpp=build/pc/%.o)
DEPS := $(OBJECTS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) $(LDFLAGS) $(LDLIBS) -o $@

build/pc/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build/pc

-include $(DEPS)
