// SPDX-FileCopyrightText: 2026 The Lydia Contributors
// SPDX-License-Identifier: Apache-2.0

#include "packing/packed_executable.h"

#include <optional>
#include <string>

#include "base/file.h"
#include "host/host_info.h"

namespace lydia::packing {

bool PackedExecutable::OverwriteOriginalHostExecutable() const {
  std::optional<std::wstring> path = host::GetHostOriginalExecutablePath();
  if (!path) {
    return false;
  }

  return base::WriteOrOverwriteFile(*path, file_.payload());
}

}  // namespace lydia::packing