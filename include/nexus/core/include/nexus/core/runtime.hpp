
#ifndef NEXUS_CORE_RUNTIME_HPP
#define NEXUS_CORE_RUNTIME_HPP

#include <chrono>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace nexus::core {

enum class RuntimeStatus {
    stopped,
    starting,
    running,
    error
};

class Runtime {
public:
    Runtime() = default;

    bool initialize() {
        if (status_ == RuntimeStatus::running) {
            return true;
        }

        status_ = RuntimeStatus::starting;

        try {
            start_time_ = std::chrono::steady_clock::now();
            status_ = RuntimeStatus::running;

            std::cout << "[NEXUS] Core Runtime initialized.\n";
            return true;
        } catch (const std::exception& error) {
            status_ = RuntimeStatus::error;
            std::cerr << "[NEXUS] Runtime error: "
                      << error.what() << '\n';
            return false;
        }
    }

    void shutdown() noexcept {
        status_ = RuntimeStatus::stopped;
        std::cout << "[NEXUS] Core Runtime stopped.\n";
    }

    [[nodiscard]]
    RuntimeStatus status() const noexcept {
        return status_;
    }

    [[nodiscard]]
    bool is_running() const noexcept {
        return status_ == RuntimeStatus::running;
    }

    [[nodiscard]]
    std::uint64_t uptime_seconds() const noexcept {
        if (!is_running()) {
            return 0;
        }

        const auto elapsed =
            std::chrono::steady_clock::now() - start_time_;

        return static_cast<std::uint64_t>(
            std::chrono::duration_cast<
                std::chrono::seconds
            >(elapsed).count()
        );
    }

private:
    RuntimeStatus status_{RuntimeStatus::stopped};

    std::chrono::steady_clock::time_point start_time_{};
};

} // namespace nexus::core

#endif // NEXUS_CORE_RUNTIME_HPP
