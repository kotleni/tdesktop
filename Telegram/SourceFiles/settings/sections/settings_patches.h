#pragma once

#include "settings/settings_type.h"

namespace Settings {

[[nodiscard]] Type PatchesId();
void InitPatchesFromSettings();

} // namespace Settings
