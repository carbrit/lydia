// SPDX-FileCopyrightText: 2026 The Lydia Contributors
// SPDX-License-Identifier: Apache-2.0

#include "packing/packed_file.h"

#include <windows.h>

#include "absl/log/check.h"

#include <cstddef>
#include <optional>
#include <span>
#include <string>

namespace {

[[nodiscard]] std::optional<std::span<const std::byte>> FindPEResourceSpan(
    const std::wstring& name) {
  HMODULE module = GetModuleHandle(nullptr);
  if (!module) {
    return std::nullopt;
  }

  HRSRC resource_info = FindResourceW(module, name.c_str(), RT_RCDATA);
  if (!resource_info) {
    return std::nullopt;
  }

  HGLOBAL resource_handle = LoadResource(module, resource_info);
  const void* data = LockResource(resource_handle);
  const DWORD size = SizeofResource(module, resource_info);
  CHECK(data != nullptr && size != 0);

  return std::span(static_cast<const std::byte*>(data), size);
}

}  // namespace

namespace lydia::packing {

std::optional<PackedFile> PackedFile::Load(const std::wstring& name) {
  std::optional<std::span<const std::byte>> payload = FindPEResourceSpan(name);
  if (!payload.has_value()) {
    return std::nullopt;
  }

  return PackedFile(*payload);
}

}  // namespace lydia::packing