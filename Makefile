CXX = g++
CXXFLAGS = -std=c++14 -Wall -Wextra -O2
MODEL = models/vase.obj
ANGLE = 0
OBJECTS = build/obj.o build/camera.o build/vertex_shader.o build/clipping.o build/viewport.o build/rasterizer.o build/z_buffer.o build/interpolation.o build/texture.o build/pixel_shader.o build/output.o
HEADERS = src/types.h src/obj.h src/camera.h src/vertex_shader.h src/clipping.h src/viewport.h src/rasterizer.h src/z_buffer.h src/interpolation.h src/texture.h src/pixel_shader.h src/output.h
EXT =
ifeq ($(OS),Windows_NT)
  EXT = .exe
endif

.PHONY: all clean run test window
all: lab3$(EXT)

lab3$(EXT): build/main.o $(OBJECTS)
	$(CXX) build/main.o $(OBJECTS) -o $@

build:
ifeq ($(OS),Windows_NT)
	if not exist build mkdir build
else
	mkdir -p build
endif

build/main.o: src/main.cpp $(HEADERS) | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

build/obj.o: src/obj.cpp src/obj.h src/types.h | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

build/camera.o: src/camera.cpp src/camera.h src/types.h | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

build/vertex_shader.o: src/vertex_shader.cpp src/vertex_shader.h src/types.h | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

build/clipping.o: src/clipping.cpp src/clipping.h src/types.h | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

build/viewport.o: src/viewport.cpp src/viewport.h src/types.h | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

build/rasterizer.o: src/rasterizer.cpp src/rasterizer.h src/types.h | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

build/z_buffer.o: src/z_buffer.cpp src/z_buffer.h src/types.h | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

build/interpolation.o: src/interpolation.cpp src/interpolation.h src/types.h | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

build/texture.o: src/texture.cpp src/texture.h src/types.h | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

build/pixel_shader.o: src/pixel_shader.cpp src/pixel_shader.h src/types.h | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

build/output.o: src/output.cpp src/output.h src/types.h | build
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

run: all
	./lab3$(EXT) "$(MODEL)" $(ANGLE)

test: src/tests.cpp $(HEADERS) $(OBJECTS)
	$(CXX) $(CXXFLAGS) -Isrc src/tests.cpp $(OBJECTS) -o checks$(EXT)
	./checks$(EXT)

window: $(OBJECTS) src/main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -Isrc -DWINDOW src/main.cpp $(OBJECTS) -o window$(EXT) -lsfml-graphics -lsfml-window -lsfml-system
	./window$(EXT) "$(MODEL)" $(ANGLE)

clean:
ifeq ($(OS),Windows_NT)
	powershell.exe -NoProfile -Command "Remove-Item -LiteralPath (('$(OBJECTS) build/main.o lab3.exe checks.exe window.exe frame.bmp').Split(' ')) -ErrorAction SilentlyContinue; exit 0"
else
	rm -f $(OBJECTS) build/main.o lab3 checks window frame.bmp
endif
