#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "../Toggles.hpp"
using namespace geode::prelude;

struct $modify(EditorUI) {
    void onPlaytest(cocos2d::CCObject* sender) {
        EditorUI::onPlaytest(sender);
        if (vanta::main::hideTriggers) {
        }
    }
};