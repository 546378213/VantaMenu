#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <imgui-cocos.hpp>
#include "../Toggles.hpp"

using namespace geode::prelude;

struct $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }
        return true;
    }
};