cmake_minimum_required(VERSION 3.10)
project(ico_lib)

# Compiler settings
set(CMAKE_C_FLAGS "-Wall -O2 -g0 -Os -s")
set(CMAKE_CXX_FLAGS "-Wall -O2 -g0 -Os -s")

# Source files
set(SRCS src/ico_decode.c src/ico_encode.c)

# Create static library
add_library(ico STATIC ${SRCS})

# Include directories
target_include_directories(ico PRIVATE src)

# Installation settings
install(TARGETS ico DESTINATION lib)
install(DIRECTORY src/ DESTINATION include FILES_MATCHING PATTERN "*.h")

# Custom cleaning target (with a new name to avoid conflict)
add_custom_target(clean_files ALL
    COMMAND rm -f ${CMAKE_BINARY_DIR}/*.o ${CMAKE_BINARY_DIR}/libico.a
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)
