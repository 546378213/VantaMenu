#include <Geode/Geode.hpp>
#include <Geode/fmod/fmod.hpp>
#include "../Toggles.hpp"

using namespace geode::prelude;

namespace vanta::hooks::ChannelControl {
    FMOD_RESULT setVolume(FMOD::Channel *channel, float volume) {
        return channel->setVolume(volume);
    }
}