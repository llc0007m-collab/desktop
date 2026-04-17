#pragma once
#include <windows.h>
#include <atomic>
#include <filesystem>
#include <functional>
#include <thread>

namespace dio {

class Watcher {
public:
    using Callback = std::function<void()>;
    Watcher() = default;
    ~Watcher();

    bool Start(const std::filesystem::path& dir, Callback cb);
    void Stop();

private:
    std::thread       m_thread;
    std::atomic<bool> m_running{false};
    HANDLE            m_dir = INVALID_HANDLE_VALUE;
};

} // namespace dio
