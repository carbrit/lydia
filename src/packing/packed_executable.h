// SPDX-FileCopyrightText: 2026 The Lydia Contributors
// SPDX-License-Identifier: Apache-2.0

#ifndef LYDIA_PACKING_PACKED_EXECUTABLE_H_
#define LYDIA_PACKING_PACKED_EXECUTABLE_H_

#include <cstddef>
#include <optional>
#include <span>
#include <string>

#include "packing/packed_file.h"

namespace lydia::packing {

class PackedExecutable {
 public:
  [[nodiscard]] static std::optional<PackedExecutable> Load(
      const std::wstring& name) {
    std::optional<PackedFile> file = PackedFile::Load(name);
    if (!file) {
      return std::nullopt;
    }
    return PackedExecutable(*file);
  }

  [[nodiscard]] bool OverwriteOriginalHostExecutable() const;

 private:
  explicit PackedExecutable(PackedFile file) : file_(file) {}

  PackedFile file_;
};

}  // namespace lydia::packing

#endif  // LYDIA_PACKING_PACKED_EXECUTABLE_H_