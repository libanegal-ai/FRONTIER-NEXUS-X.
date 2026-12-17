
#include <iostream>
#include "nexus/core/runtime.hpp"

int main() {
    std::cout << "====================================\n";
    std::cout << "       FRONTIER NEXUS X\n";
    std::cout << " Universal Intelligent Computing\n";
    std::cout << "====================================\n";

    nexus::core::Runtime runtime;

    if (!runtime.initialize()) {
        std::cerr << "Failed to initialize NEXUS Runtime.\n";
        return 1;
    }

    std::cout << "[NEXUS] System status: RUNNING\n";
    std::cout << "[NEXUS] Core Runtime is operational.\n";

    runtime.shutdown();

    return 0;
}
