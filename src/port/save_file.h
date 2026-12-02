// Save files written so that a crash or a full disk never loses the previous save: the new contents go to a
// temporary file first, which then replaces the save; the first write of a run keeps a backup of the old file
// (<save>.backups, the last 5). From Plethron's launcher_reliability.cpp.
#pragma once
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>

namespace Port {
std::string PathUtf8(const std::filesystem::path& path);
bool WriteProtectedSave(const std::filesystem::path& path, const uint8_t* data, size_t size, std::string& error);
// The first save failure since the last call, for a message in the window (empty when none).
void ReportSaveFailure(const std::string& error);
std::string TakeSaveFailure();
} // namespace Port
