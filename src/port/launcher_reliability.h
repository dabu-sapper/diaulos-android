#pragma once
#include <array>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace Port {
struct LauncherSlot { bool enabled = false; std::string rom, save; };
struct LauncherCheck { std::vector<std::string> errors, warnings; };
LauncherCheck CheckLauncherFiles(const std::filesystem::path& directory, const std::string& save,
                                 const std::array<LauncherSlot, 4>& slots);
// (WriteProtectedSave, ReportSaveFailure, TakeSaveFailure: save_file.h)
bool ExportStadiumSave(const std::filesystem::path& source, const std::filesystem::path& directory,
                        std::string& exported, std::string& error);
// Before the config is loaded: an empty or unreadable config is renamed to <config>.broken and replaced by
// <config>.bak when that holds a JSON object (else the game starts with default settings); a good config is copied
// to <config>.bak. Returns what was done for the log, empty when the config was fine or absent.
std::string RecoverConfigFile(const std::filesystem::path& path);
std::string RedactDiagnosticLog(const std::string& text);
bool ExportLauncherDiagnostics(const std::filesystem::path& directory, const std::string& build,
                                const std::string& requested, const std::string& active,
                                std::string& exported, std::string& error);
} // namespace Port
