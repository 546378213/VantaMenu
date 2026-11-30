#include <Geode/Geode.hpp>
#include <Geode/modify/HardStreak.hpp>
#include "../Toggles.hpp"

using namespace geode::prelude;

struct $modify(HardStreak) {
    void updateStroke(float dt) {
        if (vanta::main::customWaveTrail) {
        }
        HardStreak::updateStroke(dt);
    }
};