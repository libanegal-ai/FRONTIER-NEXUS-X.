
#ifndef NEXUS_CPU_ENGINE_HPP
#define NEXUS_CPU_ENGINE_HPP

#include <cstddef>
#include <cstdint>
#include <string>

namespace nexus::cpu {

struct CPUInfo {
    std::string vendor;
    std::string model;
    std::uint32_t cores{0};
    std::uint32_t threads{0};
};

class CPUEngine {
public:
    CPUEngine() = default;

    bool initialize(const CPUInfo& info) {
        if (info.cores == 0 || info.threads == 0) {
            return false;
        }

        cpu_info_ = info;
        initialized_ = true;
        return true;
    }

    [[nodiscard]]
    bool is_initialized() const noexcept {
        return initialized_;
    }

    [[nodiscard]]
    const CPUInfo& information() const noexcept {
        return cpu_info_;
    }

    void shutdown() noexcept {
        initialized_ = false;
    }

private:
    CPUInfo cpu_info_{};
    bool initialized_{false};
};

} // namespace nexus::cpu

#endif // NEXUS_CPU_ENGINE_HPP
