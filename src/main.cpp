#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/OverlayManager.hpp>
using namespace geode::prelude;

// Bad code.
$on_mod(Loaded){
    listenForSettingChanges<int64_t>("intensity", [](int64_t value) {
        auto enabled = Mod::get()->getSettingValue<bool>("mod-enabled");
        auto overlay = OverlayManager::get()->getChildByID("overlay"_spr);
        if (overlay) {
            auto dim = static_cast<GLubyte>(std::clamp<int64_t>(value, 0, 170));
            static_cast<CCLayerColor*>(overlay)->setOpacity(dim);
        }
    });
    listenForSettingChanges<bool>("mod-enabled", [](bool value){
        auto overlay = OverlayManager::get()->getChildByID("overlay"_spr);
        if (overlay) {
            overlay->setVisible(value);
        }
    });
}

// Should i call this stuff on mod loaded?
class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        auto intensity = Mod::get()->getSettingValue<int64_t>("intensity");
        auto dim = static_cast<GLubyte>(std::clamp<int64_t>(intensity, 0, 170));
        
        auto overlayManager = OverlayManager::get();
        if (!overlayManager->getChildByID("overlay"_spr)){
            auto overlay = CCLayerColor::create({0, 0, 0, dim});
            overlay->setID("overlay"_spr);
            overlayManager->addChild(overlay, 100);
        }
        return true;
    };
};
