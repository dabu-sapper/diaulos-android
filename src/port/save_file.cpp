#include "save_file.h"
#include "file_io.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <mutex>
#include <set>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#include <io.h>
#else
#include <unistd.h>
#endif

namespace fs = std::filesystem;
namespace Port {
std::string PathUtf8(const fs::path& path) {
    const auto text = path.u8string();
    return {text.begin(), text.end()};
}
namespace {
std::atomic<unsigned> serial{0};
std::mutex saveMutex, failureMutex;
std::string saveFailure;
std::set<fs::path> backedUp;
std::string Unique() {
    return std::to_string(std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count()) + "-" + std::to_string(serial++);
}
bool WriteNew(const fs::path& p, const uint8_t* data, size_t size, std::string& error) {
    FILE* out = OpenFileUtf8(PathUtf8(p).c_str(), "wbx");
    if (!out) { error = "Cannot create file: " + PathUtf8(p); return false; }
    bool ok = (size == 0 || fwrite(data, 1, size, out) == size) && fflush(out) == 0;
#ifdef _WIN32
    if (ok) ok = _commit(_fileno(out)) == 0;
#else
    if (ok) ok = fsync(fileno(out)) == 0;
#endif
    if (fclose(out) != 0) ok = false;
    if (!ok) { std::error_code ec; fs::remove(p, ec); error = "Could not finish writing: " + PathUtf8(p); }
    return ok;
}
} // namespace

bool WriteProtectedSave(const fs::path& source, const uint8_t* data, size_t size, std::string& error) {
    std::lock_guard<std::mutex> guard(saveMutex);
    const auto path = fs::absolute(source).lexically_normal();
    const auto temporary = path.parent_path() / fs::u8path(".diaulos-save-" + Unique());
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    if (ec) { error = "Cannot create save folder: " + ec.message(); return false; }
    if (!WriteNew(temporary, data, size, error)) return false;
    if (!backedUp.count(path) && fs::exists(path, ec)) {
        const auto backups = fs::u8path(PathUtf8(path) + ".backups");
        fs::create_directories(backups, ec);
        if (!ec) fs::copy_file(path, backups / fs::u8path(Unique() + ".bak"), fs::copy_options::none, ec);
        if (ec) { fs::remove(temporary); error = "Cannot back up the existing save; it was kept unchanged: " + ec.message(); return false; }
        std::vector<fs::path> entries;
        for (fs::directory_iterator it(backups, ec), end; !ec && it != end; it.increment(ec))
            if (it->is_regular_file() && it->path().extension() == ".bak") entries.push_back(it->path());
        std::sort(entries.begin(), entries.end());
        if (!ec) {
            while (entries.size() > 5) {
                fs::remove(entries.front(), ec);
                if (ec) break;
                entries.erase(entries.begin());
            }
        }
        if (ec) {
            std::error_code cleanup; fs::remove(temporary, cleanup);
            error = "Cannot maintain save backups; the active file was kept unchanged: " + ec.message(); return false;
        }
    }
#ifdef _WIN32
    if (!MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        fs::remove(temporary, ec); error = "Could not replace save; the previous file was preserved."; return false;
    }
#else
    fs::rename(temporary, path, ec);
    if (ec) { fs::remove(temporary); error = "Could not replace save; the previous file was preserved."; return false; }
#endif
    backedUp.insert(path);
    return true;
}

void ReportSaveFailure(const std::string& error) { std::lock_guard<std::mutex> guard(failureMutex); if (saveFailure.empty()) saveFailure = error; }
std::string TakeSaveFailure() { std::lock_guard<std::mutex> guard(failureMutex); auto error = saveFailure; saveFailure.clear(); return error; }
} // namespace Port
