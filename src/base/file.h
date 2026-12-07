// SPDX-FileCopyrightText: 2026 The Lydia Contributors
// SPDX-License-Identifier: Apache-2.0

#ifndef LYDIA_BASE_FILE_H_
#define LYDIA_BASE_FILE_H_

#include <cstddef>
#include <span>
#include <string>

namespace lydia::base {

[[nodiscard]] bool WriteOrOverwriteFile(const std::wstring& path,
                                        std::span<const std::byte> data);

}  // namespace lydia::base

#endif  // LYDIA_BASE_FILE_H_