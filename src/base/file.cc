// SPDX-FileCopyrightText: 2026 The Lydia Contributors
// SPDX-License-Identifier: Apache-2.0

#include "base/file.h"

#include <windows.h>

#include <cstddef>
#include <span>
#include <string>

namespace lydia::base {

bool WriteOrOverwriteFile(const std::wstring& path,
                          std::span<const std::byte> data) {
  constexpr int kMaxAttempts = 10;
  constexpr DWORD kRetryDelayMs = 200;

  for (int attempt = 0; attempt < kMaxAttempts; ++attempt) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file != INVALID_HANDLE_VALUE) {
      DWORD bytes_written = 0;
      bool success =
          WriteFile(file, data.data(), static_cast<DWORD>(data.size()),
                    &bytes_written, nullptr) &&
          bytes_written == data.size();

      CloseHandle(file);
      return success;
    }

    Sleep(kRetryDelayMs);
  }

  return false;
}

}  // namespace lydia::base