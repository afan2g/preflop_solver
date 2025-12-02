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
		${PROJECT_SOURCE_DIR}/include
)

# Find the prebuilt phevaluator library in the repo `lib/` directory
find_library(PHEV_LIBRARY
	NAMES pheval phevaluator libpheval libphevaluator
	PATHS "${PROJECT_SOURCE_DIR}/lib"
	NO_DEFAULT_PATH
)

if (NOT PHEV_LIBRARY)
	message(FATAL_ERROR "libpheval not found in ${PROJECT_SOURCE_DIR}/lib. Place libpheval(.a/.lib) there or adjust CMAKE_PREFIX_PATH.")
endif()

target_link_libraries(preflop_solver
	PRIVATE
		${PHEV_LIBRARY}
)

if (MSVC)
	target_compile_options(preflop_solver PRIVATE /W4)
else()
	target_compile_options(preflop_solver PRIVATE -Wall -Wextra -Wpedantic)
endif()

