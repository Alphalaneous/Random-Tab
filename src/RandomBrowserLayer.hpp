#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace random_tab {

class RandomBrowserLayer : public LevelBrowserLayer {
public:
    static RandomBrowserLayer* create(std::vector<int> ids);

    void loadPage_();
protected:
    bool init(std::vector<int> ids);

    void cleanUI();

    void loadLevelsFinished(cocos2d::CCArray* levels, char const* key, int type);
    void loadLevelsFailed(char const* key, int type);
    void setupPageInfo(std::string info, char const* key);

    std::vector<int> m_ids;
    Ref<CCArray> m_levelsRef;

    bool m_loaded = false;

    CCMenuItemSpriteExtra* m_shuffleButton;
};

}