#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include "../Toggles.hpp"
using namespace geode::prelude;

struct $modify(LevelEditorLayer) {
    void onStopPlaytest() {
        LevelEditorLayer::onStopPlaytest();
    }

    void updateVisibility(float dt) {
        LevelEditorLayer::updateVisibility(dt);
        if (vanta::main::hideTriggers) {
        }
        if (vanta::main::rgbIcons) {
        }
    }
};