#include "LevelSearchLayer.hpp"
#include <raydeeux.pages_api/PageMenu.h>
#include "../RandomLayer.hpp"

bool RandomTabLevelSearchLayer::init(int type) {
    if (!LevelSearchLayer::init(type)) return false;
    if (type) return true;

    auto winSize = CCDirector::get()->getWinSize();

    auto quickSearchMenu = getChildByID("quick-search-menu");
    if (!quickSearchMenu) return true;

    auto randomButtonSprite = SearchButton::create("GJ_longBtn04_001.png", "Random", 0.5f, "GJ_sFollowedIcon_001.png", 1.f);
    
    Ref oldIcon = randomButtonSprite->m_icon;
    randomButtonSprite->m_icon->removeFromParent();

    auto randomIcon = CCSprite::create("random.png"_spr);
    randomIcon->setPosition(oldIcon->getPosition());

    randomButtonSprite->addChild(randomIcon);
    randomButtonSprite->m_icon = randomIcon;

    auto randomTabButton = geode::Button::createWithNode(randomButtonSprite, [this] (auto sender) {
        m_searchInput->onClickTrackNode(false);
        random_tab::RandomLayer::create()->show();

        //auto transitionFade = CCTransitionFade::create(0.5f, random_tab::RandomLayer::scene());
        //CCDirector::get()->pushScene(transitionFade);
    });

    quickSearchMenu->addChild(randomTabButton);

    auto layout = RowLayout::create();
    layout->setGrowCrossAxis(true);
    layout->setCrossAxisOverflow(false);
    layout->setAxisAlignment(AxisAlignment::Center);
    layout->setCrossAxisAlignment(AxisAlignment::Center);
    layout->ignoreInvisibleChildren(true);

    quickSearchMenu->setContentSize({365.f, 116.f});
    quickSearchMenu->ignoreAnchorPointForPosition(false);
    quickSearchMenu->setPosition({quickSearchMenu->getPosition().x, winSize.height / 2.f + 28.f});
    quickSearchMenu->setLayout(layout);

    static_cast<PageMenu*>(quickSearchMenu)->setPaged(9, PageOrientation::HORIZONTAL, 422.f);

    return true;
}