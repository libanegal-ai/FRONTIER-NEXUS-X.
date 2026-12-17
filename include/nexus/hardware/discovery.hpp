
#ifndef NEXUS_HARDWARE_DISCOVERY_HPP
#define NEXUS_HARDWARE_DISCOVERY_HPP

#include <string>
#include <vector>

namespace nexus::hardware {

enum class DeviceType {
    cpu,
    gpu,
    npu,
    fpga,
    unknown
};

struct DeviceInfo {
    std::string id;
    std::string name;
    DeviceType type{DeviceType::unknown};
    std::string vendor;
    std::uint32_t compute_units{0};
    bool available{false};
};

class HardwareDiscovery {
public:
    HardwareDiscovery() = default;

    void register_device(const DeviceInfo& device) {
        devices_.push_back(device);
    }

    [[nodiscard]]
    const std::vector<DeviceInfo>& devices() const noexcept {
        return devices_;
    }

    [[nodiscard]]
    std::size_t device_count() const noexcept {
        return devices_.size();
    }

    void clear() noexcept {
        devices_.clear();
    }

private:
    std::vector<DeviceInfo> devices_;
};

} // namespace nexus::hardware

#endif // NEXUS_HARDWARE_DISCOVERY_HPP
