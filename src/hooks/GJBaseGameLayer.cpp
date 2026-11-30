#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/GameObject.hpp>
#include "../Toggles.hpp"

using namespace geode::prelude;

namespace {
    static bool s_insideDebugUpdate = false;
}

struct $modify(GJBaseGameLayer) {
    void updateDebugDraw() {
        s_insideDebugUpdate = PlayLayer::get() != nullptr;
        GJBaseGameLayer::updateDebugDraw();
        s_insideDebugUpdate = false;
    }

    void processCommands(float dt, bool isHalfTick, bool isLastTick) {
        GJBaseGameLayer::processCommands(dt, isHalfTick, isLastTick);
        
        if (vanta::main::showHitboxes && dynamic_cast<PlayLayer*>(this)) {
            this->updateDebugDraw();
        }
    }
};

struct $modify(GameObject) {
    void determineSlopeDirection() {
        if (s_insideDebugUpdate) return;
        GameObject::determineSlopeDirection();
    }
};