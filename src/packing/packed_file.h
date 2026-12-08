// SPDX-FileCopyrightText: 2026 The Lydia Contributors
// SPDX-License-Identifier: Apache-2.0

#ifndef LYDIA_PACKING_PACKED_FILE_H_
#define LYDIA_PACKING_PACKED_FILE_H_

#include <cstddef>
#include <optional>
#include <span>
#include <string>

namespace lydia::packing {

class PackedFile {
 public:
  [[nodiscard]] static std::optional<PackedFile> Load(const std::wstring& name);

  [[nodiscard]] std::span<const std::byte> payload() const { return payload_; }

 private:
  explicit PackedFile(std::span<const std::byte> payload) : payload_(payload) {}

  std::span<const std::byte> payload_;
};

}  // namespace lydia::packing

#endif  // LYDIA_PACKING_PACKED_FILE_H_