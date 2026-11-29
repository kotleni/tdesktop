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

inline bool &UserAvatarsEnabledFlag() {
	static auto flag = true;
	return flag;
}

[[nodiscard]] inline bool UserAvatarsEnabled() {
	return UserAvatarsEnabledFlag();
}

inline void SetUserAvatarsEnabled(bool enabled) {
	UserAvatarsEnabledFlag() = enabled;
}

inline bool &StickersEnabledFlag() {
	static auto flag = true;
	return flag;
}

[[nodiscard]] inline bool StickersEnabled() {
	return StickersEnabledFlag();
}

inline void SetStickersEnabled(bool enabled) {
	StickersEnabledFlag() = enabled;
}

inline bool &PremiumFeaturesEnabledFlag() {
	static auto flag = true;
	return flag;
}

[[nodiscard]] inline bool PremiumFeaturesEnabled() {
	return PremiumFeaturesEnabledFlag();
}

inline void SetPremiumFeaturesEnabled(bool enabled) {
	PremiumFeaturesEnabledFlag() = enabled;
}

inline bool &ArticleCreationEnabledFlag() {
	static auto flag = true;
	return flag;
}

[[nodiscard]] inline bool ArticleCreationEnabled() {
	return ArticleCreationEnabledFlag();
}

inline void SetArticleCreationEnabled(bool enabled) {
	ArticleCreationEnabledFlag() = enabled;
}

} // namespace Patches
