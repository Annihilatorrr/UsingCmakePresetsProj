add_library(calculator SHARED
    src/Calculator.cpp
)

# Used by Calculator.h to switch between dllexport (building this DLL)
# and dllimport (consuming it).
target_compile_definitions(calculator PRIVATE CALCULATOR_BUILD)

target_include_directories(calculator
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(calculator PUBLIC cxx_std_20)
