#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Toggler.hpp>
#include "AutoTaskHolder.hpp"
#include "Constants.hpp"

using namespace geode::prelude;

namespace random_tab {

class RandomLayer : public geode::Popup {
public:
    ~RandomLayer();

    static RandomLayer* create();

    bool init();
    void show();

    geode::Button* createVersionButton(ZStringView label, Version version);
    geode::Button* createDifficultyButton(ZStringView texture, Difficulty difficulty);

    void goToRandomLevel(float dt);

    void validate();

protected:
    std::vector<Ref<geode::Button>> m_versionButtons;
    std::vector<Ref<geode::Button>> m_difficultyButtons;

    geode::Button* m_twoPointTwoButton;
    geode::Button* m_randomButton;
    geode::Button* m_listButton;
    geode::Button* m_ratedToggle;
    geode::NineSlice* m_difficultiesContainer;
    Ref<FLAlertLayer> m_waitAlert;

    CCLayerGradient* m_backgroundGradient;
    CCParticleSystemQuad* m_particles;
    FMOD::DSP* m_lowpassDSP;

    random_tab::utils::AutoTaskHolder<web::WebResponse> m_singleLevelSearch;
};

}

