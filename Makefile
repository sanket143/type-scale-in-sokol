build-html5:
	emcmake cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build

shaders:
	sokol-shdc -f sokol -l glsl300es -i src/shaders/triangle.glsl -o src/shaders/triangle.glsl.h

libs:
	PROJECT_DIR=${CURDIR} sh vendor/sokol/update.sh
	PROJECT_DIR=${CURDIR} sh vendor/glm/update.sh
	PROJECT_DIR=${CURDIR} sh vendor/stb/update.sh

build-web: build-html5
	rm -rf build/scale-type-game.zip
	cd build && mv game.html index.html
	cd build && zip scale-type-game.zip index.html
	cd build && zip scale-type-game.zip game.data
	cd build && zip scale-type-game.zip game.js
	cd build && zip scale-type-game.zip game.wasm
