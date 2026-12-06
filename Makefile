# 台北物語 Taipei RPG
# 用法：make        編譯
#       make run    編譯並執行
#       make clean  刪除編譯產生的檔案

CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Iinclude
TARGET   = taipei_rpg
SRCS     = $(wildcard src/*.cpp)
OBJS     = $(patsubst src/%.cpp,build/%.o,$(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: src/%.cpp include/*.h
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build $(TARGET)

.PHONY: all run clean
