#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include "../Toggles.hpp"
using namespace geode::prelude;

struct $modify(GameStatsManager) {
    bool isItemUnlocked(UnlockType type, int id) {
        bool value = GameStatsManager::isItemUnlocked(type, id);
        if (vanta::main::musicUnlocker && type == UnlockType::GJItem && id == 17) {
            return true;
        }
        return value;
    }
};