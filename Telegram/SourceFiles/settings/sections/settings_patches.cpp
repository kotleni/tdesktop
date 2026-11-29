#include "settings/sections/settings_patches.h"

#include "core/application.h"
#include "core/core_settings.h"
#include "data/data_global.h"
#include "lang/lang_keys.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "settings/sections/settings_main.h"
#include "ui/qt_object_factory.h"
#include "ui/rp_widget.h"
#include "ui/widgets/buttons.h"
#include "ui/wrap/vertical_layout.h"

#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

namespace Settings {

using namespace Builder;

namespace {

constexpr auto kStoriesEnabledKey = "patches-stories-enabled"_cs;
constexpr auto kUserAvatarsEnabledKey = "patches-user-avatars-enabled"_cs;
constexpr auto kStickersEnabledKey = "patches-stickers-enabled"_cs;
constexpr auto kPremiumFeaturesEnabledKey = "patches-premium-enabled"_cs;
constexpr auto kArticleCreationEnabledKey = "patches-articles-enabled"_cs;

void BuildPatchesSection(SectionBuilder &builder) {
	builder.addSkip();
	const auto stories = builder.addButton({
		.id = u"patches/stories"_q,
		.title = tr::lng_patches_stories(),
		.toggled = rpl::single(::Patches::StoriesEnabled()),
		.keywords = { u"patches"_q, u"stories"_q },
	});
	if (stories) {
		stories->toggledValue(
		) | rpl::on_next([](bool enabled) {
			Core::App().settings().writePref<bool>(
				kStoriesEnabledKey,
				enabled);
			Core::App().saveSettingsDelayed();
			::Patches::SetStoriesEnabled(enabled);
		}, stories->lifetime());
	}
	builder.addDividerText(tr::lng_patches_stories_about());
	builder.addSkip();
	const auto avatars = builder.addButton({
		.id = u"patches/avatars"_q,
		.title = tr::lng_patches_avatars(),
		.toggled = rpl::single(::Patches::UserAvatarsEnabled()),
		.keywords = { u"patches"_q, u"avatars"_q, u"userpics"_q },
	});
	if (avatars) {
		avatars->toggledValue(
		) | rpl::on_next([](bool enabled) {
			Core::App().settings().writePref<bool>(
				kUserAvatarsEnabledKey,
				enabled);
			Core::App().saveSettingsDelayed();
			::Patches::SetUserAvatarsEnabled(enabled);
		}, avatars->lifetime());
	}
	builder.addDividerText(tr::lng_patches_avatars_about());
	builder.addSkip();
	const auto stickers = builder.addButton({
		.id = u"patches/stickers"_q,
		.title = tr::lng_patches_stickers(),
		.toggled = rpl::single(::Patches::StickersEnabled()),
		.keywords = { u"patches"_q, u"stickers"_q },
	});
	if (stickers) {
		stickers->toggledValue(
		) | rpl::on_next([](bool enabled) {
			Core::App().settings().writePref<bool>(
				kStickersEnabledKey,
				enabled);
			Core::App().saveSettingsDelayed();
			::Patches::SetStickersEnabled(enabled);
		}, stickers->lifetime());
	}
	builder.addDividerText(tr::lng_patches_stickers_about());
	builder.addSkip();
	const auto premium = builder.addButton({
		.id = u"patches/premium"_q,
		.title = tr::lng_patches_premium(),
		.toggled = rpl::single(::Patches::PremiumFeaturesEnabled()),
		.keywords = { u"patches"_q, u"premium"_q, u"gifs"_q },
	});
	if (premium) {
		premium->toggledValue(
		) | rpl::on_next([](bool enabled) {
			Core::App().settings().writePref<bool>(
				kPremiumFeaturesEnabledKey,
				enabled);
			Core::App().saveSettingsDelayed();
			::Patches::SetPremiumFeaturesEnabled(enabled);
		}, premium->lifetime());
	}
	builder.addDividerText(tr::lng_patches_premium_about());
	builder.addSkip();
	const auto articles = builder.addButton({
		.id = u"patches/articles"_q,
		.title = tr::lng_patches_articles(),
		.toggled = rpl::single(::Patches::ArticleCreationEnabled()),
		.keywords = { u"patches"_q, u"articles"_q, u"telegraph"_q },
	});
	if (articles) {
		articles->toggledValue(
		) | rpl::on_next([](bool enabled) {
			Core::App().settings().writePref<bool>(
				kArticleCreationEnabledKey,
				enabled);
			Core::App().saveSettingsDelayed();
			::Patches::SetArticleCreationEnabled(enabled);
		}, articles->lifetime());
	}
	builder.addDividerText(tr::lng_patches_articles_about());
	builder.addSkip();
}

class Patches : public Section<Patches> {
public:
	Patches(
		QWidget *parent,
		not_null<Window::SessionController*> controller);

	[[nodiscard]] rpl::producer<QString> title() override;

private:
	void setupContent();

};

const auto kMeta = BuildHelper({
	.id = Patches::Id(),
	.parentId = MainId(),
	.title = &tr::lng_settings_patches,
	.icon = &st::menuIconExperimental,
}, [](SectionBuilder &builder) {
	BuildPatchesSection(builder);
});

const SectionBuildMethod kPatchesSection = kMeta.build;

Patches::Patches(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

rpl::producer<QString> Patches::title() {
	return tr::lng_settings_patches();
}

void Patches::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);

	build(content, kPatchesSection);

	Ui::ResizeFitChild(this, content);
}

} // namespace

Type PatchesId() {
	return Patches::Id();
}

void InitPatchesFromSettings() {
	static auto once = false;
	if (once) {
		return;
	}
	once = true;
	auto &settings = Core::App().settings();
	::Patches::SetStoriesEnabled(
		settings.readPref<bool>(kStoriesEnabledKey, false));
	::Patches::SetUserAvatarsEnabled(
		settings.readPref<bool>(kUserAvatarsEnabledKey, true));
	::Patches::SetStickersEnabled(
		settings.readPref<bool>(kStickersEnabledKey, true));
	::Patches::SetPremiumFeaturesEnabled(
		settings.readPref<bool>(kPremiumFeaturesEnabledKey, true));
	::Patches::SetArticleCreationEnabled(
		settings.readPref<bool>(kArticleCreationEnabledKey, true));
}

} // namespace Settings
