#include "RandomLayer.hpp"
#include <Geode/modify/LevelBrowserLayer.hpp>
#include <asp/iter.hpp>
#include "CCValueTo.hpp"
#include "Utils.hpp"
#include "RandomBrowserLayer.hpp"
#include "RandomHandler.hpp"

namespace random_tab {

RandomLayer::~RandomLayer() {
    if (m_lowpassDSP) {
        FMODAudioEngine::get()->m_backgroundMusicChannel->removeDSP(m_lowpassDSP);
        m_lowpassDSP->release();
    }
}

RandomLayer* RandomLayer::create() {
    auto ret = new RandomLayer();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool RandomLayer::init() {
    if (!geode::Popup::init({420.f, 280.f}, "GJ_square05.png")) return false;

    m_bgSprite->setColor({60, 50, 80});
    setID("random-layer"_spr);

    m_backgroundGradient = CCLayerGradient::create({20, 0, 30, 0}, {0, 0, 0, 0}, {0, 1});
    m_backgroundGradient->setZOrder(-2);
    m_backgroundGradient->setContentSize(getContentSize());
    m_backgroundGradient->setAnchorPoint({0.5f, 0.5f});
    m_backgroundGradient->ignoreAnchorPointForPosition(false);
    m_backgroundGradient->setPosition(getContentSize() / 2.f);
    m_backgroundGradient->setID("background-gradient"_spr);

    addChild(m_backgroundGradient);

    m_particles = CCParticleSystemQuad::createWithTotalParticles(500, false);
    m_particles->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("particle_11_001.png"));
    m_particles->setDuration(-1.f);
    m_particles->setLife(10.f);
    m_particles->setLifeVar(8.f);
    m_particles->setSpeed(10.f);
    m_particles->setSpeedVar(5.f);
    m_particles->setEmissionRate(20.f);
    m_particles->setAngle(-90.f);
    m_particles->setAngleVar(90.f);
    m_particles->setStartSize(15.f);
    m_particles->setStartSizeVar(10.f);
    m_particles->setEndSize(5.f);
    m_particles->setEndSizeVar(3.f);
    m_particles->setStartSpinVar(30.f);
    m_particles->setEndSpinVar(5.f);
    m_particles->setStartColor(ccColor4F{1.f, 1.f, 1.f, 1.f});
    m_particles->setStartColorVar(ccColor4F{1.f, 1.f, 1.f, 1.f});
    m_particles->setEndColor(ccColor4F{1.f, 1.f, 1.f, 0.f});
    m_particles->setEndColorVar(ccColor4F{1.f, 1.f, 1.f, 0.f});
    m_particles->setFadeInTime(5.f);
    m_particles->setFadeInTimeVar(3.f);
    m_particles->setBlendAdditive(false);
    m_particles->setGravity({0.f, 10.f});
    m_particles->setRadialAccelVar(10.f);
    m_particles->setTangentialAccelVar(10.f);
    m_particles->setPosVar({getContentWidth(), 10.f});

    m_particles->setPosition({getContentWidth() / 2.f, 0.f});
    m_particles->setZOrder(-1);
    m_particles->setID("question-mark-particles"_spr);

    addChild(m_particles);

    setKeypadEnabled(true);
    setTouchEnabled(true);

    m_closeBtn->setScale(1.f);
    m_closeBtn->setPosition(m_closeBtn->getPosition() + CCPoint{6.f, -6.f});

    auto logo = CCSprite::create("random-tab-logo.png"_spr);
    logo->setScale(0.9f);
    logo->setPosition({m_mainLayer->getContentWidth() / 2.f, m_mainLayer->getContentHeight() - 30.f});
    logo->setID("random-tab-logo"_spr);

    auto searchContainer = geode::NineSlice::create("GJ_square06.png");
    searchContainer->setContentSize({365.f, 45.f});
    searchContainer->setPosition({m_mainLayer->getContentWidth() / 2.f, m_mainLayer->getContentHeight() / 2.f + 60.f});
    searchContainer->setColor({45, 35, 55});
    searchContainer->setOpacity(128);
    searchContainer->setLayout(SimpleRowLayout::create()
        ->setGap(10.f)
        ->setPadding({5.f, 5.f, 5.f, 5.f})
    );
    searchContainer->setID("search-container"_spr);

    auto listButtonSpr = CCSpriteWithHue::createWithSpriteFrameName("GJ_longBtn03_001.png");
    listButtonSpr->setHueDegrees(170.f);
    auto listButtonLabel = geode::Label::create("Randomize Them!", "bigFont.fnt");
    listButtonLabel->setPosition(listButtonSpr->getContentSize() / 2.f + CCPoint{0.f, 1.f});
    listButtonLabel->setScale(0.5f);
    listButtonSpr->addChild(listButtonLabel);

    auto listButton = geode::Button::createWithNode(listButtonSpr, [this] (auto sender) {
        auto browserLayer = random_tab::RandomBrowserLayer::create(RandomHandler::get()->getRandomIDsList(100));

        auto scene = CCScene::create();
        scene->addChild(browserLayer);

        auto transitionFade = CCTransitionFade::create(0.5, scene);
        CCDirector::get()->pushScene(transitionFade);
    });
    listButton->setID("list-button"_spr);

    listButtonSpr->setCascadeColorEnabled(true);
    listButtonSpr->setCascadeOpacityEnabled(true);

    auto randomLevelSpr = CCSpriteWithHue::createWithSpriteFrameName("GJ_longBtn03_001.png");
    randomLevelSpr->setHueDegrees(170.f);
    auto randomLevelLabel = geode::Label::create("I'm Feeling Lucky!", "bigFont.fnt");
    randomLevelLabel->setPosition(randomLevelSpr->getContentSize() / 2.f + CCPoint{0.f, 1.f});
    randomLevelLabel->setScale(0.5f);
    randomLevelSpr->addChild(randomLevelLabel);

    auto randomLevelButton = geode::Button::createWithNode(randomLevelSpr, [this] (auto sender) {
        goToRandomLevel(0);
    });
    randomLevelButton->setID("random-level-button"_spr);

    randomLevelSpr->setCascadeColorEnabled(true);
    randomLevelSpr->setCascadeOpacityEnabled(true);

    searchContainer->addChild(listButton);
    searchContainer->addChild(randomLevelButton);

    searchContainer->updateLayout();

    auto filtersLabel = geode::Label::create("Filters", "bigFont.fnt");
    filtersLabel->setAnchorPoint({0.5f, 1.f});
    filtersLabel->setPosition({m_mainLayer->getContentWidth() / 2.f - 15.f, searchContainer->boundingBox().getMinY() - 15.f});
    filtersLabel->setScale(0.4f);
    filtersLabel->setID("filters-label"_spr);
    filtersLabel->validate();

    auto clearBtn = geode::Button::createWithSpriteFrameName("GJ_resetBtn_001.png", [this] (auto sender) {
        geode::createQuickPopup("Clear Filters", "Do you want to <cr>reset</c> all your <cy>filters</c>?", "No", "Yes", [this] (FLAlertLayer*, bool confirmed) {
            if (confirmed) {
                RandomHandler::get()->resetFilters();
                validate();
            }
        }, true);
    });
    clearBtn->setScale(0.8f);
    clearBtn->setPosition({filtersLabel->boundingBox().getMaxX() + clearBtn->getScaledContentWidth() / 2.f + 10.f, filtersLabel->boundingBox().getMidY()});
    clearBtn->setID("clear-button"_spr);

    auto difficultiesContainer = geode::NineSlice::create("GJ_square06.png");
    difficultiesContainer->setContentSize({365.f, 50.f});
    difficultiesContainer->setAnchorPoint({0.5f, 1.f});
    difficultiesContainer->setPosition({m_mainLayer->getContentWidth() / 2.f, filtersLabel->boundingBox().getMinY() - 8.f});
    difficultiesContainer->setColor({45, 35, 55});
    difficultiesContainer->setOpacity(128);
    difficultiesContainer->setID("difficulties-container"_spr);
    difficultiesContainer->setLayout(SimpleRowLayout::create()
        ->setGap(15.f)
        ->setMainAxisScaling(AxisScaling::ScaleDown)
        ->setCrossAxisScaling(AxisScaling::ScaleDown)
        ->setMainAxisAlignment(MainAxisAlignment::Even)
        ->setPadding({15.f, 10.f, 20.f, 10.f})
    );

    auto ratedToggleContents = CCNodeRGBA::create();
    ratedToggleContents->setAnchorPoint({0.5f, 0.5f});
    ratedToggleContents->setContentSize({60.f, 50.f});
    ratedToggleContents->setCascadeColorEnabled(true);
    ratedToggleContents->setCascadeOpacityEnabled(true);

    auto bigStar = CCSprite::createWithSpriteFrameName("GJ_bigStar_001.png");
    bigStar->setPosition({40.f, 33.f});
    bigStar->setRotation(5.f);
    ratedToggleContents->addChild(bigStar);

    auto bigMoon = CCSprite::createWithSpriteFrameName("GJ_bigMoon_001.png");
    bigMoon->setPosition({23.f, 17.f});
    bigMoon->setRotation(-3.f);
    ratedToggleContents->addChild(bigMoon);

    m_ratedToggle = geode::Button::createWithNode(ratedToggleContents, [this] (auto sender) {
        auto handler = RandomHandler::get();
        handler->setRatedOnly(!handler->isRatedOnly());
        validate();
    });

    m_ratedToggle->setScale(0.7f);
    m_ratedToggle->setID("rated-toggle"_spr);

    difficultiesContainer->addChild(m_ratedToggle);

    difficultiesContainer->addChild(createDifficultyButton("difficulty_01_btn_001.png", Difficulty::Easy, "easy-toggle"_spr));
    difficultiesContainer->addChild(createDifficultyButton("difficulty_02_btn_001.png", Difficulty::Normal, "normal-toggle"_spr));
    difficultiesContainer->addChild(createDifficultyButton("difficulty_03_btn_001.png", Difficulty::Hard, "hard-toggle"_spr));
    difficultiesContainer->addChild(createDifficultyButton("difficulty_04_btn_001.png", Difficulty::Harder, "harder-toggle"_spr));
    difficultiesContainer->addChild(createDifficultyButton("difficulty_05_btn_001.png", Difficulty::Insane, "insane-toggle"_spr));
    difficultiesContainer->addChild(createDifficultyButton("difficulty_06_btn_001.png", Difficulty::Demon, "demon-toggle"_spr));
    difficultiesContainer->addChild(createDifficultyButton("difficulty_auto_btn_001.png", Difficulty::Auto, "auto-toggle"_spr));
    
    difficultiesContainer->updateLayout();

    auto versionsContainer = geode::NineSlice::create("GJ_square06.png");
    versionsContainer->setContentSize({365.f, 50.f});
    versionsContainer->setAnchorPoint({0.5f, 1.f});
    versionsContainer->setPosition({m_mainLayer->getContentWidth() / 2.f, difficultiesContainer->boundingBox().getMinY() - 6.f});
    versionsContainer->setColor({45, 35, 55});
    versionsContainer->setOpacity(128);
    versionsContainer->setID("versions-container"_spr);
    versionsContainer->setLayout(RowLayout::create()
        ->setGap(5.f)
        ->setGrowCrossAxis(true)
        ->setAutoScale(false)
        ->setPadding({5.f, 10.f, 5.f, 10.f})
    );

    versionsContainer->addChild(createVersionButton(" 1.0 ", Version::v1p0, "v1p0-toggle"_spr));
    versionsContainer->addChild(createVersionButton(" 1.1 ", Version::v1p1, "v1p1-toggle"_spr));
    versionsContainer->addChild(createVersionButton(" 1.2 ", Version::v1p2, "v1p2-toggle"_spr));
    versionsContainer->addChild(createVersionButton(" 1.3 ", Version::v1p3, "v1p3-toggle"_spr));
    versionsContainer->addChild(createVersionButton(" 1.4 ", Version::v1p4, "v1p4-toggle"_spr));
    versionsContainer->addChild(createVersionButton(" 1.5 ", Version::v1p5, "v1p5-toggle"_spr));
    versionsContainer->addChild(createVersionButton(" 1.6 ", Version::v1p6, "v1p6-toggle"_spr));
    versionsContainer->addChild(createVersionButton(" 1.7 ", Version::v1p7, "v1p7-toggle"_spr));
    versionsContainer->addChild(createVersionButton(" 1.8 ", Version::v1p8, "v1p8-toggle"_spr));
    versionsContainer->addChild(createVersionButton(" 1.9 ", Version::v1p9, "v1p9-toggle"_spr));
    versionsContainer->addChild(createVersionButton(" 2.0 ", Version::v2p0, "v2p0-toggle"_spr));
    versionsContainer->addChild(createVersionButton(" 2.1 ", Version::v2p1, "v2p1-toggle"_spr));

    m_twoPointTwoButton = createVersionButton(" 2.2 ", Version::v2p2, "v2p2-toggle"_spr);
    versionsContainer->addChild(m_twoPointTwoButton);

    m_randomButton = createVersionButton(" Random ", Version::Random, "random-toggle"_spr);
    versionsContainer->addChild(m_randomButton);

    versionsContainer->updateLayout();

    geode::addSideArt(m_mainLayer, SideArt::All, SideArtStyle::PopupGold);

    m_mainLayer->addChild(logo);
    m_mainLayer->addChild(filtersLabel);

    m_mainLayer->addChild(difficultiesContainer);
    m_mainLayer->addChild(versionsContainer);
    m_mainLayer->addChild(searchContainer);

    m_mainLayer->addChild(clearBtn);

    validate();

    FMODAudioEngine::get()->m_system->createDSPByType(FMOD_DSP_TYPE_MULTIBAND_EQ, &m_lowpassDSP);
    m_lowpassDSP->setParameterInt(FMOD_DSP_MULTIBAND_EQ_A_FILTER, FMOD_DSP_MULTIBAND_EQ_FILTER_LOWPASS_24DB);

    addOnEnterCallback([this] {
        OverlayManager::get()->stopActionByTag(66190207);

        auto action = CCValueTo<float>::create(0.5f, 22000.f, 500.f, [self = Ref(this)] (float t, float start, float end, float& value) {
            value = start + (end - start) * t;

            float cutoff = start * std::pow(end / start, t);

            self->m_lowpassDSP->setParameterFloat(FMOD_DSP_MULTIBAND_EQ_A_FREQUENCY, cutoff);
        });

        action->setTag(66190207);

        OverlayManager::get()->runAction(action);

        FMODAudioEngine::get()->m_backgroundMusicChannel->addDSP(0, m_lowpassDSP);
    });

    addOnExitCallback([this] {
        if (!m_lowpassDSP) return;
        
        OverlayManager::get()->stopActionByTag(66190207);

        auto action = CCSequence::createWithTwoActions(
            CCValueTo<float>::create(0.5f, 500.f, 22000.f, [self = Ref(this)] (float t, float start, float end, float& value) {
                value = start + (end - start) * t;

                float cutoff = start * std::pow(end / start, t);

                self->m_lowpassDSP->setParameterFloat(FMOD_DSP_MULTIBAND_EQ_A_FREQUENCY, cutoff);
            }), 
            CallFuncExt::create([this] {
                FMODAudioEngine::get()->m_backgroundMusicChannel->removeDSP(m_lowpassDSP);
            })
        );

        action->setTag(66190207);

        OverlayManager::get()->runAction(action);
    });

    return true;
}

// copied from DailyLevelPage
void RandomLayer::show() {
    if (m_noElasticity) {
        Popup::show();
        return;
    }
    auto opacity = getOpacity();
    auto target = m_mainLayer->getPosition();
    m_mainLayer->setPosition({-160.f, target.y});
    m_mainLayer->runAction(CCEaseElasticOut::create(CCMoveTo::create(0.5f, target), 0.6f));
    
    m_backgroundGradient->runAction(CCValueTo<int>::create(0.14f, 0, 200, [this] (float t, int start, int end, int& value) {
        value = start + (end - start) * t;
        m_backgroundGradient->setStartOpacity(value);
    }));
    m_backgroundGradient->runAction(CCValueTo<int>::create(0.14f, 0, 240, [this] (float t, int start, int end, int& value) {
        value = start + (end - start) * t;
        m_backgroundGradient->setEndOpacity(value);
    }));

    auto scene = CCDirector::get()->getRunningScene();
    CCNode* parent = m_scene;
    if (!parent) {
        m_ZOrder = scene->getHighestChildZ() + 1 < 105 ? 105 : scene->getHighestChildZ() + 1;
        parent = scene;
    }
    if (m_ZOrder == 0) m_ZOrder = 105;
    parent->addChild(this, m_ZOrder);
    setOpacity(0);
    runAction(CCFadeTo::create(0.14f, opacity));
    setVisible(true);
}

geode::Button* RandomLayer::createVersionButton(ZStringView label, Version version, std::string id) {
    auto versionLabel = geode::Label::create(label.c_str(), "bigFont.fnt");
    versionLabel->setScale(0.5f);
    
    auto btn = geode::Button::createWithNode(versionLabel, [this, version] (auto sender) {
        auto& filter = RandomHandler::get()->getFilteredVersions();

        if (filter.contains(version)) {
            filter.erase(version);
        }
        else {
            if (version == Version::Random) {
                filter.clear();
            }
            else {
                filter.erase(Version::Random);
            }

            filter.insert(version);
        }
        validate();
    });

    btn->setTag(static_cast<int>(version));
    btn->setID(std::move(id));

    m_versionButtons.push_back(btn);

    return btn;
}

geode::Button* RandomLayer::createDifficultyButton(ZStringView texture, Difficulty difficulty, std::string id) {
    auto difficultySprite = CCSprite::createWithSpriteFrameName(texture.c_str());
    difficultySprite->setScale(0.8f);

    auto btn = geode::Button::createWithNode(difficultySprite, [this, difficulty] (auto sender) {
        auto& filter = RandomHandler::get()->getFilteredDifficulties();

        if (filter.contains(difficulty)) {
            filter.erase(difficulty);
        }
        else {
            filter.insert(difficulty);
        }
        validate();
    });

    btn->setTag(static_cast<int>(difficulty));
    btn->setID(std::move(id));

    m_difficultyButtons.push_back(btn);

    return btn;
}

void RandomLayer::goToRandomLevel(float dt) {
    auto handler = RandomHandler::get();

    m_singleLevelSearch.end();

    if (!m_waitAlert) {
        m_waitAlert = geode::createQuickPopup("Finding Level", "Please wait...", "Cancel", nullptr, [this] (FLAlertLayer*, bool confirm) {
            m_singleLevelSearch.end();
            m_waitAlert = nullptr;
        });
    }

    SearchType type = SearchType::Type19;
    int idCount = 100;

    if (handler->getFilteredVersions().contains(Version::Random) && handler->isRatedOnly()) {
        idCount = 1000;
        type = SearchType::MapPackOnClick;
    }
    else if (handler->isRatedOnly()) {
        idCount = 11;
    }

    auto ids = RandomHandler::get()->getRandomIDsList(idCount);

    m_singleLevelSearch = random_tab::utils::searchFor(ids, type, this, [this] (geode::Result<CCArray*> levelsRes) {
        if (!levelsRes) {
            if (m_waitAlert) {
                m_waitAlert->removeFromParent();
            }
            m_waitAlert = nullptr;

            geode::createQuickPopup("Oops", "An <cr>Error</c> occurred searching for a level.", "OK", nullptr, nullptr);
            return;
        }

        auto levels = levelsRes.unwrap();
        if (levels->count() == 0) {
            scheduleOnce(schedule_selector(RandomLayer::goToRandomLevel), 1);
            return;
        }

        auto level = levels->asExt<GJGameLevel*>()[0];
        if (m_waitAlert) {
            m_waitAlert->removeFromParent();
        }
        m_waitAlert = nullptr;

        auto infoLayer = LevelInfoLayer::create(level, false);
        if (infoLayer->m_level->m_levelString.empty()) {
            infoLayer->downloadLevel();
        }
        
        auto scene = CCScene::create();
        scene->addChild(infoLayer);

        auto transitionFade = CCTransitionFade::create(0.5, scene);
        CCDirector::get()->pushScene(transitionFade);
    });
}

void RandomLayer::validate() {
    auto handler = RandomHandler::get();

    for (const auto& btn : m_versionButtons) {
        bool selected = handler->getFilteredVersions().contains(static_cast<Version>(btn->getTag()));
        btn->setColor(selected ? ccColor3B{255, 255, 255} : ccColor3B{125, 125, 125});
        btn->setOpacity(selected ? 255 : 180);
    }

    for (const auto& btn : m_difficultyButtons) {
        bool selected = handler->getFilteredDifficulties().contains(static_cast<Difficulty>(btn->getTag()));

        auto selectedColor = selected ? ccColor3B{255, 255, 255} : ccColor3B{125, 125, 125};
        if (!handler->isRatedOnly()) {
            selectedColor = selected ? ccColor3B{180, 180, 180} : ccColor3B{90, 90, 90};
        }

        btn->setColor(selectedColor);
        btn->setOpacity(handler->isRatedOnly() ? 255 : 125);
        btn->setEnabled(handler->isRatedOnly());
    }

    m_ratedToggle->setColor(handler->isRatedOnly() ? ccColor3B{255, 255, 255} : ccColor3B{125, 125, 125});
    m_ratedToggle->setOpacity(handler->isRatedOnly() ? 255 : 125);

    RandomHandler::get()->saveFilters();
}

}
