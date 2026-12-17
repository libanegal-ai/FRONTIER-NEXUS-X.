
#ifndef NEXUS_HAL_HARDWARE_INTERFACE_HPP
#define NEXUS_HAL_HARDWARE_INTERFACE_HPP

#include <cstddef>
#include <cstdint>
#include <string>

namespace nexus::hal {

enum class HardwareType {
    cpu,
    gpu,
    npu,
    fpga,
    unknown
};

struct HardwareCapabilities {
    std::uint32_t compute_units{0};
    std::uint64_t memory_bytes{0};
    bool supports_parallel_execution{false};
};

class HardwareInterface {
public:
    virtual ~HardwareInterface() = default;

    [[nodiscard]]
    virtual std::string name() const = 0;

    [[nodiscard]]
    virtual HardwareType type() const noexcept = 0;

    [[nodiscard]]
    virtual HardwareCapabilities capabilities() const noexcept = 0;

    virtual bool initialize() = 0;

    virtual void shutdown() noexcept = 0;

    [[nodiscard]]
    virtual bool is_available() const noexcept = 0;
};

} // namespace nexus::hal

#endif // NEXUS_HAL_HARDWARE_INTERFACE_HPP
