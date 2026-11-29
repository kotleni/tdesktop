#pragma once

namespace Patches {

inline bool &StoriesEnabledFlag() {
	static auto flag = false;
	return flag;
}

[[nodiscard]] inline bool StoriesEnabled() {
	return StoriesEnabledFlag();
}

inline void SetStoriesEnabled(bool enabled) {
	StoriesEnabledFlag() = enabled;
}

} // namespace Patches
