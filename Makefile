build-html5:
	emcmake cmake -B build && cmake --build build

shaders:
	sokol-shdc -f sokol -l glsl300es -i src/shaders/triangle.glsl -o src/shaders/triangle.glsl.h

libs:
	PROJECT_DIR=${CURDIR} sh vendor/sokol/update.sh
	PROJECT_DIR=${CURDIR} sh vendor/glm/update.sh
	PROJECT_DIR=${CURDIR} sh vendor/stb/update.sh

