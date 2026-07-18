build-html5:
	emcmake cmake -B build && cmake --build build

compile-shaders:
	sokol-shdc -f sokol -l glsl300es -i src/shaders/triangle.glsl -o src/shaders/triangle.glsl.h

update-libs:
	PROJECT_DIR=${CURDIR} sh vendor/sokol/update.sh
	PROJECT_DIR=${CURDIR} sh vendor/glm/update.sh

