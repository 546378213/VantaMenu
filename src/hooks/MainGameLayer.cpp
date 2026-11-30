#include <Geode/Geode.hpp>
#include <Geode/modify/MenuGameLayer.hpp>
#include "../Toggles.hpp"

using namespace geode::prelude;

struct $modify(MenuGameLayer) {
    void update(float dt) {
        if (vanta::main::menuGameplay && m_playerObject) {
        }
        MenuGameLayer::update(dt);
    }
};