#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include "../Toggles.hpp"

using namespace geode::prelude;

struct $modify(PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        if (vanta::main::hidePause) {
        }
    }
};