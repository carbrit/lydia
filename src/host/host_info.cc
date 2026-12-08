// SPDX-FileCopyrightText: 2026 The Lydia Contributors
// SPDX-License-Identifier: Apache-2.0

#include "host/host_info.h"

#include <windows.h>

#include <optional>
#include <string>

namespace lydia::host {

namespace {

constexpr wchar_t kLydiaRegistryKey[] = L"Software\\Lydia";
constexpr wchar_t kHostKeyValueName[] = L"OriginalExecutablePath";

class ScopedRegistryKey {
 public:
  explicit ScopedRegistryKey(HKEY key) : key_(key) {}
  ~ScopedRegistryKey() { RegCloseKey(key_); }

  [[nodiscard]] HKEY get() const { return key_; }

 private:
  HKEY key_;
};

[[nodiscard]] std::optional<std::wstring> GetHostExecutablePath() {
  wchar_t path[MAX_PATH];
  DWORD length = GetModuleFileNameW(nullptr, path, MAX_PATH);
  if (length == 0) {
    return std::nullopt;
  }

  return std::wstring(path, length);
}

}  // namespace

bool SaveHostOriginalExecutablePath() {
  std::optional<std::wstring> path = GetHostExecutablePath();
  if (!path) {
    return false;
  }

  HKEY raw_key;
  if (RegCreateKeyExW(HKEY_LOCAL_MACHINE, kLydiaRegistryKey, 0, nullptr, 0,
                      KEY_WRITE, nullptr, &raw_key, nullptr) != ERROR_SUCCESS) {
    return false;
  }
  ScopedRegistryKey key(raw_key);

  return RegSetValueExW(key.get(), kHostKeyValueName, 0, REG_SZ,
                        reinterpret_cast<const BYTE*>(path->c_str()),
                        static_cast<DWORD>((path->size() + 1) *
                                           sizeof(wchar_t))) == ERROR_SUCCESS;
}

std::optional<std::wstring> GetHostOriginalExecutablePath() {
  wchar_t value[MAX_PATH];
  DWORD size = sizeof(value);

  if (RegGetValueW(HKEY_LOCAL_MACHINE, kLydiaRegistryKey, kHostKeyValueName,
                   RRF_RT_REG_SZ, nullptr, value, &size) != ERROR_SUCCESS) {
    return std::nullopt;
  }

  return std::wstring(value);
}

bool IsHostOriginalExecutablePathSaved() {
  return GetHostOriginalExecutablePath().has_value();
}

}  // namespace lydia::host