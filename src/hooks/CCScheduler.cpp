#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include "../Toggles.hpp"

using namespace geode::prelude;

struct $modify(CCScheduler) {
    void update(float dt) {
        cocos2d::CCScheduler::update(dt);
    }
};