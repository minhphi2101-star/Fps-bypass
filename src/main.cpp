#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

static void applyFps() {
	auto fps = Mod::get()->getSettingValue<int64_t>("fps");
	if (fps < 1) return;
	CCDirector::get()->setAnimationInterval(1.0 / static_cast<double>(fps));
}

class $modify(FpsMenuLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) return false;
		applyFps();
		return true;
	}
};

$on_mod(Loaded) {
	listenForSettingChanges<int64_t>("fps", [](int64_t) {
		applyFps();
	});
}
