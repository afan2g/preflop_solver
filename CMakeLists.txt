cmake_minimum_required(VERSION 3.16)

project(preflop_solver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
	src/main.cpp
	src/Board.cpp
	src/Card.cpp
	src/Deck.cpp
	src/Hand.cpp
)

add_executable(preflop_solver ${SOURCES})

target_include_directories(preflop_solver
	PRIVATE
		${PROJECT_SOURCE_DIR}/include/preflop_solver
)

if (MSVC)
	target_compile_options(preflop_solver PRIVATE /W4)
else()
	target_compile_options(preflop_solver PRIVATE -Wall -Wextra -Wpedantic)
endif()

