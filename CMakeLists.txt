cmake_minimum_required(VERSION 3.16)
project(SimpleCompiler)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/lexer/lexer.cpp
    src/lexer/token.cpp
    src/parser/parser.cpp
    src/parser/ast.cpp
    src/parser/ast_printer.cpp
    src/semantic/semantic_analyzer.cpp
    src/semantic/symbol_table.cpp
    src/codegen/code_generator.cpp
    src/codegen/llvm_generator.cpp
    src/codegen/assembly_generator.cpp
    src/runtime/virtual_machine.cpp
    src/runtime/bytecode.cpp
    src/utils/error_handler.cpp
    src/utils/logger.cpp
    src/utils/file_utils.cpp
    src/utils/string_utils.cpp
    src/optimizer/optimizer.cpp
    src/optimizer/constant_folding.cpp
    src/optimizer/dead_code_elimination.cpp
    src/optimizer/inline_expansion.cpp
)

# Header files
set(HEADERS
    include/lexer/lexer.h
    include/lexer/token.h
    include/parser/parser.h
    include/parser/ast.h
    include/parser/ast_printer.h
    include/semantic/semantic_analyzer.h
    include/semantic/symbol_table.h
    include/codegen/code_generator.h
    include/codegen/llvm_generator.h
    include/codegen/assembly_generator.h
    include/runtime/virtual_machine.h
    include/runtime/bytecode.h
    include/utils/error_handler.h
    include/utils/logger.h
    include/utils/file_utils.h
    include/utils/string_utils.h
    include/optimizer/optimizer.h
    include/optimizer/constant_folding.h
    include/optimizer/dead_code_elimination.h
    include/optimizer/inline_expansion.h
    include/types.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Compiler flags
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -O2)

# Copy test files to build directory
file(COPY ${CMAKE_SOURCE_DIR}/tests DESTINATION ${CMAKE_BINARY_DIR})
file(COPY ${CMAKE_SOURCE_DIR}/examples DESTINATION ${CMAKE_BINARY_DIR})

# Enable testing
enable_testing()
add_subdirectory(tests)
