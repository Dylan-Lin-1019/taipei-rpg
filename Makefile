# 台北物語 Taipei RPG
#
#   make            編譯終端機版  -> ./taipei_rpg
#   make run        編譯並執行終端機版
#   make gui        編譯 GUI 版（第一次會自動下載 raylib）-> ./taipei_rpg_gui
#   make gui-run    編譯並執行 GUI 版
#   make web        用 Emscripten 編譯兩個網頁版到 web-dist/（GitHub Actions 會自動做）
#   make clean      刪除編譯產生的檔案

CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Iinclude

# 遊戲核心（兩個版本共用）
CORE_SRCS = src/Character.cpp src/Enemy.cpp src/Game.cpp src/Item.cpp src/Location.cpp \
            src/NPC.cpp src/Player.cpp src/Quest.cpp src/Storage.cpp
TERM_SRCS = $(CORE_SRCS) src/ConsoleUI.cpp src/main.cpp
GUI_SRCS  = $(CORE_SRCS) gui/GuiApp.cpp gui/gui_main.cpp
HEADERS   = $(wildcard include/*.h) $(wildcard gui/*.h)

# ---------------- 終端機版 ----------------
TARGET    = taipei_rpg
TERM_OBJS = $(patsubst %.cpp,build/%.o,$(TERM_SRCS))

all: $(TARGET)

$(TARGET): $(TERM_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: %.cpp $(HEADERS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

# ---------------- GUI 版（macOS + raylib）----------------
GUI_TARGET = taipei_rpg_gui
RAYLIB_DIR = third_party/raylib
GUI_FLAGS  = $(CXXFLAGS) -Igui -I$(RAYLIB_DIR)/include
GUI_LIBS   = $(RAYLIB_DIR)/lib/libraylib.a -framework CoreVideo -framework IOKit \
             -framework Cocoa -framework GLUT -framework OpenGL
GUI_OBJS   = $(patsubst %.cpp,build/gui/%.o,$(GUI_SRCS))

gui: $(GUI_TARGET)

$(RAYLIB_DIR)/lib/libraylib.a:
	sh tools/setup_raylib_mac.sh

assets/charset.txt: $(TERM_SRCS) $(GUI_SRCS) $(HEADERS)
	python3 tools/gen_charset.py

build/gui/%.o: %.cpp $(HEADERS) $(RAYLIB_DIR)/lib/libraylib.a
	@mkdir -p $(dir $@)
	$(CXX) $(GUI_FLAGS) -c $< -o $@

$(GUI_TARGET): $(GUI_OBJS) assets/charset.txt
	$(CXX) $(GUI_FLAGS) -o $@ $(GUI_OBJS) $(GUI_LIBS)

gui-run: $(GUI_TARGET)
	./$(GUI_TARGET)

# ---------------- 網頁版（需要 Emscripten）----------------
RAYLIB_WEB_SRC = third_party/raylib-src
RAYLIB_WEB_LIB = build/web/raylib/libraylib.a
WEB_OUT        = web-dist
EMXX           = em++
EMCC           = emcc
# 每次編譯給檔案加上版本號，避免瀏覽器一直用舊的快取
BUILD_ID      := $(shell git rev-parse --short HEAD 2>/dev/null || date +%s)
BUST           = sed -i.bak -e 's/__BUILD_ID__/$(BUILD_ID)/g' -e 's/src="\{0,1\}index\.js"\{0,1\}/src="index.js?v=$(BUILD_ID)"/'

$(RAYLIB_WEB_SRC)/src/raylib.h:
	git clone --depth 1 --branch 5.5 https://github.com/raysan5/raylib.git $(RAYLIB_WEB_SRC)

$(RAYLIB_WEB_LIB): $(RAYLIB_WEB_SRC)/src/raylib.h
	@mkdir -p build/web/raylib
	cd build/web/raylib && for f in rcore rshapes rtextures rtext utils rmodels raudio; do \
		$(EMCC) -c ../../../$(RAYLIB_WEB_SRC)/src/$$f.c -Os -DPLATFORM_WEB -DGRAPHICS_API_OPENGL_ES2 || exit 1; \
	done && emar rcs libraylib.a *.o

web: web-terminal web-gui
	cp web/index.html $(WEB_OUT)/index.html

web-terminal: assets/charset.txt
	@mkdir -p $(WEB_OUT)/terminal
	$(EMXX) -std=c++11 -O2 -Iinclude $(TERM_SRCS) -o $(WEB_OUT)/terminal/index.html \
		--shell-file web/terminal_shell.html -lidbfs.js -sASYNCIFY -sALLOW_MEMORY_GROWTH \
		-sEXPORTED_RUNTIME_METHODS=stringToUTF8,FS -sEXIT_RUNTIME=1
	$(BUST) $(WEB_OUT)/terminal/index.html && rm $(WEB_OUT)/terminal/index.html.bak

web-gui: $(RAYLIB_WEB_LIB) assets/charset.txt
	@mkdir -p $(WEB_OUT)/gui
	$(EMXX) -std=c++11 -O2 -Iinclude -Igui -I$(RAYLIB_WEB_SRC)/src -DPLATFORM_WEB $(GUI_SRCS) $(RAYLIB_WEB_LIB) \
		-o $(WEB_OUT)/gui/index.html --shell-file web/gui_shell.html -lidbfs.js \
		-sUSE_GLFW=3 -sALLOW_MEMORY_GROWTH -sGL_ENABLE_GET_PROC_ADDRESS=1 -sEXPORTED_RUNTIME_METHODS=FS \
		--preload-file assets/fonts/jf-openhuninn-2.1.ttf --preload-file assets/charset.txt
	$(BUST) $(WEB_OUT)/gui/index.html && rm $(WEB_OUT)/gui/index.html.bak

clean:
	rm -rf build $(TARGET) $(GUI_TARGET) $(WEB_OUT) assets/charset.txt

.PHONY: all run gui gui-run web web-terminal web-gui clean
