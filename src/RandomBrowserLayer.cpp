#include "RandomBrowserLayer.hpp"
#include "Utils.hpp"
#include "RandomHandler.hpp"

namespace random_tab {

RandomBrowserLayer* RandomBrowserLayer::create(std::vector<int> ids) {
    auto ret = new RandomBrowserLayer();
    if (ret->init(std::move(ids))) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool RandomBrowserLayer::init(std::vector<int> ids) {
    m_ids = std::move(ids);
    if (!LevelBrowserLayer::init(GJSearchObject::create(SearchType::Type19))) return false;

    auto winSize = CCDirector::get()->getWinSize();

    setupLevelBrowser(nullptr);
    cleanUI();

    auto refreshMenu = m_refreshBtn->getParent();
    if (refreshMenu) {
        refreshMenu->setAnchorPoint({1.f, 0.f});
        refreshMenu->setPosition({winSize.width - 5.f, 5.f});
        refreshMenu->setLayout(SimpleColumnLayout::create()
            ->setGap(5.f)
            ->setMainAxisScaling(AxisScaling::Fit)
            ->setCrossAxisScaling(AxisScaling::Fit)
            ->setMainAxisDirection(AxisDirection::BottomToTop)
        );

        auto shuffleSpr = CircleButtonSprite::createWithSprite("random.png"_spr);
        m_shuffleButton = CCMenuItemExt::createSpriteExtra(shuffleSpr, [this, refreshMenu] (auto sender) {
            m_ids = RandomHandler::get()->getRandomIDsList(100);
            m_refreshBtn->setVisible(false);
            m_shuffleButton->setVisible(false);

            refreshMenu->updateLayout();
            loadPage_();
        });
        m_shuffleButton->setZOrder(1);

        refreshMenu->addChild(m_shuffleButton);
        refreshMenu->updateLayout();
    }

    return true;
}

void RandomBrowserLayer::cleanUI() {
    if (auto menu = getChildByID("search-menu")) {
        menu->setVisible(false);
    }
    if (auto menu = getChildByID("prev-page-menu")) {
        menu->setVisible(false);
    }
    if (auto menu = getChildByID("next-page-menu")) {
        menu->setVisible(false);
    }
    if (auto menu = getChildByID("page-menu")) {
        menu->setVisible(false);
    }
    if (auto label = getChildByID("level-count-label")) {
        label->setVisible(false);
    }
}

void RandomBrowserLayer::loadPage_() {
    m_circle->setVisible(true);
    m_refreshBtn->setVisible(false);
    if (m_shuffleButton) {
        m_shuffleButton->setVisible(false);
    }
    m_refreshBtn->getParent()->updateLayout();

    random_tab::utils::searchFor(m_ids, SearchType::Type19, this, [this] (geode::Result<CCArray*> levelsRes) {
        if (!levelsRes) {
            loadLevelsFailed("", 0);
            return;
        }

        m_levels = levelsRes.unwrap();
        loadLevelsFinished(m_levels, "", 0);
    });
}

void RandomBrowserLayer::loadLevelsFinished(cocos2d::CCArray* levels, char const* key, int type) {
    m_levels = levels;
    m_levelsRef = levels;

    setupLevelBrowser(m_levels);
    m_circle->setVisible(false);
    m_noInternet->setVisible(false);
    m_refreshBtn->setVisible(true);
    if (m_shuffleButton) {
        m_shuffleButton->setVisible(true);
    }
    m_refreshBtn->getParent()->updateLayout();

    cleanUI();
}

void RandomBrowserLayer::loadLevelsFailed(char const* key, int type) {
    m_circle->setVisible(false);
    m_refreshBtn->setVisible(true);
    if (m_shuffleButton) {
        m_shuffleButton->setVisible(true);
    }
    m_refreshBtn->getParent()->updateLayout();

    cleanUI();
}

void RandomBrowserLayer::setupPageInfo(std::string info, char const* key) {
    // do nothing
}

}