cmake_minimum_required(VERSION 3.16)
project(3D-Function-Viewer)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

file(GLOB_RECURSE all_SRCS
		"${PROJECT_SOURCE_DIR}/src/*.c"
		)

file(GLOB external_SRCS
		"${PROJECT_SOURCE_DIR}/glad/src/glad.c"
		"${PROJECT_SOURCE_DIR}/external/fs/fs.c"
		"${PROJECT_SOURCE_DIR}/external/fs/extras/backends/zip/fs.c"
		)

add_executable(
	${PROJECT_NAME}
	${all_SRCS}
	${external_SRCS}
)

find_package(SDL3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(ccd REQUIRED)

target_link_libraries(${PROJECT_NAME} PRIVATE
	SDL3::SDL3
	OpenGL::GL
	ccd
	m
)

target_include_directories(${PROJECT_NAME} PRIVATE
	"${PROJECT_SOURCE_DIR}/include/"
	"${PROJECT_SOURCE_DIR}/glad/include/"
	"${PROJECT_SOURCE_DIR}/data/"
	"${PROJECT_SOURCE_DIR}/external/stb/"
	"${PROJECT_SOURCE_DIR}/external/fs/"
	"${PROJECT_SOURCE_DIR}/external/cglm/include/"
)

target_compile_options(${PROJECT_NAME} PRIVATE 
	-Wall
	-Wextra
	-Wpedantic
)
