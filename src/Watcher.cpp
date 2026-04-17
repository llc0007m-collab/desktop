#include "Watcher.h"

namespace dio {

Watcher::~Watcher() { Stop(); }

bool Watcher::Start(const std::filesystem::path& dir, Callback cb) {
    m_dir = CreateFileW(dir.c_str(), FILE_LIST_DIRECTORY,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (m_dir == INVALID_HANDLE_VALUE) return false;

    m_running = true;
    m_thread = std::thread([this, cb]{
        BYTE  buffer[4096];
        DWORD bytes = 0;
        const DWORD filter =
            FILE_NOTIFY_CHANGE_FILE_NAME |
            FILE_NOTIFY_CHANGE_DIR_NAME  |
            FILE_NOTIFY_CHANGE_LAST_WRITE;
        while (m_running.load()) {
            if (!ReadDirectoryChangesW(m_dir, buffer, sizeof(buffer), FALSE,
                                       filter, &bytes, nullptr, nullptr)) {
                break;
            }
            if (cb) cb();
        }
    });
    return true;
}

void Watcher::Stop() {
    m_running = false;
    if (m_dir != INVALID_HANDLE_VALUE) {
        CancelIoEx(m_dir, nullptr);
        CloseHandle(m_dir);
        m_dir = INVALID_HANDLE_VALUE;
    }
    if (m_thread.joinable()) m_thread.join();
}

} // namespace dio
