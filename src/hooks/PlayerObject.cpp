#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include "../Toggles.hpp"

using namespace geode::prelude;

struct $modify(PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);
        
        if (vanta::main::freezePlayer) {
            m_playerSpeed = 0.0f;
        }
    }

    void pushButton(PlayerButton btn) {
        PlayerObject::pushButton(btn);
    }

    void releaseButton(PlayerButton btn) {
        PlayerObject::releaseButton(btn);
    }
};