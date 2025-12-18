#include <iostream>
#include <filesystem>
#include "Calculator.h"

int main([[maybe_unused]] int argc, [[maybe_unused]] char** argv)
{
    std::filesystem::path exePath = std::filesystem::canonical(argv[0]);
    std::filesystem::path exeDir = exePath.parent_path();

    std::cout << "==== Executable directory: " << exeDir << '\n';
    std::cout << "Hello, from UsingCmakePresetsApp!\n";

    calc::Calculator c;
    std::cout << "2 + 3 = " << c.add(2, 3) << "\n";
    std::cout << "7 - 5 = " << c.sub(7, 5) << "\n";
    std::cout << "6 * 4 = " << c.mul(6, 4) << "\n";
    std::cout << "8 / 2 = " << c.div(8, 2) << "\n";
}
