#include <Geode/Geode.hpp>
#include <Geode/modify/HardStreak.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

namespace {
    // Temporarily applies the user's thickness / pulse settings to a HardStreak
    // for the duration of one call, then restores the game's own values so
    // nothing compounds from frame to frame.
    struct TrailScope {
        HardStreak* streak;
        float waveSize;
        float pulseSize;

        explicit TrailScope(HardStreak* s) : streak(s), waveSize(s->m_waveSize), pulseSize(s->m_pulseSize) {
            auto* mod = Mod::get();
            streak->m_waveSize *= static_cast<float>(mod->getSettingValue<double>("trail-thickness"));
            if (!mod->getSettingValue<bool>("trail-pulse")) {
                streak->m_pulseSize = 1.f;
            }
        }
        ~TrailScope() {
            streak->m_waveSize = waveSize;
            streak->m_pulseSize = pulseSize;
        }
    };
}

class $modify(ThinHardStreak, HardStreak) {
    void addPoint(CCPoint point) {
        TrailScope scope(this);
        HardStreak::addPoint(point);
    }

    void updateStroke(float dt) {
        TrailScope scope(this);
        HardStreak::updateStroke(dt);
    }
};

class $modify(ThinPlayerObject, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);
        if (m_isDart && m_regularTrail && Mod::get()->getSettingValue<bool>("hide-icon-streak")) {
            m_regularTrail->setVisible(false);
        }
    }
};
