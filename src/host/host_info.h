// SPDX-FileCopyrightText: 2026 The Lydia Contributors
// SPDX-License-Identifier: Apache-2.0

#ifndef LYDIA_HOST_HOST_INFO_H_
#define LYDIA_HOST_HOST_INFO_H_

#include <optional>
#include <string>

namespace lydia::host {

[[nodiscard]] std::optional<std::wstring> GetHostExecutablePath();

[[nodiscard]] bool SaveHostOriginalExecutablePath();
[[nodiscard]] std::optional<std::wstring> GetHostOriginalExecutablePath();
[[nodiscard]] bool IsHostOriginalExecutablePathSaved();

}  // namespace lydia::host

#endif  // LYDIA_HOST_HOST_INFO_H_