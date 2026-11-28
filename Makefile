CXX      ?= g++
CXXFLAGS ?= -O0
CXXFLAGS += -std=c++23 -Wall -Wextra -Wpedantic $(shell pkg-config --cflags sdl2)
LDLIBS   += $(shell pkg-config --libs sdl2)

TARGET := cardrl
OBJS   := main.o

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	$(RM) $(TARGET) $(OBJS)
