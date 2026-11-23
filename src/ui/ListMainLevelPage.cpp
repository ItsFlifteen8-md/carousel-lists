#include "ListMainLevelPage.hpp"

#include <Geode/Geode.hpp>
#include <emerald/make/Make.hpp>
#include "../main.hpp"

using namespace geode::prelude;
using namespace emerald;

bool ListMainLevelPage::init(ListMainLevelLayer* layer) {
    if (!CCLayer::init()) return false;

    ignoreAnchorPointForPosition(false);
    setAnchorPoint({.5f, .5f});
    m_layer = layer;

    m_button = Make<Button>::createNode(Make<NineSlice>::create("square02_001.png").size(340.f, 95.f).opacity(125).id("background"), [this](auto) {
        onPlay();
    })
        .id("play-button")
        .scaleMult(1.1f)
        .parentAtPos(this, Anchor::Center, {0.f, 60.f});

    m_titleRow = Make<CCNode>::create()
        .id("title-row")
        .anchor(.5f, .5f)
        .children(
            Make<CCSprite>::createFrameName("diffIcon_01_btn_001.png")
                .store(m_diffSprite)
                .id("difficulty-sprite")
                .layoutOpts(Make<AxisLayoutOptions>::create().autoScale(false))
                .childAtPos(Make<CCSprite>::create().zOrder(-2).id("featured-sprite"), Anchor::Center, {0.f, -5.5f})
                .scale(1.1f),
            Make<Label>::create("Level Name", "bigFont.fnt")
                .store(m_titleLabel)
                .id("title-label")
                .scale(.915f)
                .limitWidth(250.f)
                .anchor(0.f, .5f)
        )
        .layout(Make<RowLayout>::create()
            .gap(15.f)
            .align(AxisAlignment::Center)
            .autoScale(true)
            .autoGrow(false))
        .parentAtPos(m_button, Anchor::Center, {0, 3.f});

    Make<Button>::createLabel("Level Author", "goldFont.fnt", [this](auto) {
        if (m_layer->m_locked) return;
        ProfilePage::create(m_level->m_accountID,false)->show();
    })
        .id("creator-label")
        .scale(.7f)
        .withDisplayNodeCast<Label>([this](auto lab) {
            lab.store(m_creatorLabel);
        })
        .parentAtPos(m_button, Anchor::Bottom, {0.f, 13.f});

    m_starsContainer = Make<CCNode>::create()
        .id("stars-container")
        .anchor(1.f, .5f)
        .children(
            Make<Label>::create("0", "bigFont.fnt")
                .store(m_starsLabel)
                .id("stars-label")
                .scale(.5f),
            Make<CCSprite>::createFrameName("GJ_starsIcon_001.png")
                .store(m_starsIcon)
                .id("stars-icon")
                .scale(.7f)
        )
        .layout(Make<RowLayout>::create()
            .autoScale(false)
            .autoGrow(true)
            .gap(3.75f)
            .align(AxisAlignment::End))
        .parentAtPos(m_button, Anchor::TopRight, {-6.75f, -13.f});

    m_orbsContainer = Make<CCNode>::create()
        .id("orbs-container")
        .anchor(0.f, .5f)
        .children(
            Make<Label>::create("0/0", "bigFont.fnt")
                .store(m_orbsLabel)
                .id("orbs-label")
                .scale(.4f),
            Make<CCSprite>::createFrameName("currencyOrbIcon_001.png")
                .id("orbs-icon")
                .scale(.7f)
        )
        .layout(Make<RowLayout>::create()
            .autoScale(false)
            .autoGrow(true)
            .gap(2)
            .align(AxisAlignment::Start))
        .parentAtPos(m_button, Anchor::BottomLeft, {8.f, 11.5f});

    m_coinContainer = Make<CCNode>::create()
        .anchor(1.f, .5f)
        .children(
            Make<CCSprite>::createFrameName("GJ_coinsIcon2_001.png").id("coin-icon-1"),
            Make<CCSprite>::createFrameName("GJ_coinsIcon2_001.png").id("coin-icon-2"),
            Make<CCSprite>::createFrameName("GJ_coinsIcon2_001.png").id("coin-icon-3")
        )
        .layout(Make<RowLayout>::create()
            .autoScale(false)
            .autoGrow(true)
            .gap(3.f)
            .align(AxisAlignment::End))
        .id("coin-container")
        .parentAtPos(m_button, Anchor::BottomRight, {-4.5f, 16.f});

    m_platTime = Make<Label>::create("Best Time: 00:00.00", "goldFont.fnt")
        .id("time-label")
        .scale(.75f)
        .parentAtPos(this, Anchor::Center, {0.f, -30.f});

    m_platPoints = Make<Label>::create("Best Points: 0", "goldFont.fnt")
        .id("points-label")
        .scale(.75f)
        .parentAtPos(this, Anchor::Center, {0.f, -60.f});

    m_normProgress = Make<ProgressBar>::create(ProgressBar::Style::Solid)
        .id("normal-progress")
        .parentAtPos(this, Anchor::Center, {0.f, -30.f});
    m_normProgress->setFillColor({0, 255, 0});
    m_normProgress->showProgressLabel(true);

    m_normLabel = Make<Label>::create("Normal Mode", "bigFont.fnt")
        .id("normal-label")
        .scale(.5f)
        .parentAtPos(this, Anchor::Center, {0.f, -10.f});

    m_pracProgress = Make<ProgressBar>::create(ProgressBar::Style::Solid)
        .id("practice-progress")
        .parentAtPos(this, Anchor::Center, {0.f, -80.f});
    m_pracProgress->setFillColor({0, 255, 255});
    m_pracProgress->showProgressLabel(true);

    m_pracLabel = Make<Label>::create("Practice Mode", "bigFont.fnt")
        .id("practice-label")
        .scale(.5f)
        .parentAtPos(this, Anchor::Center, {0.f, -60.f});

    m_loadingCircle = Make<LoadingSpinner>::create(24.f)
        .id("loading-circle")
        .parentAtPos(m_button, Anchor::Top, {0, -16.f});

    m_downloadSprite = Make<CCSprite>::createFrameName("GJ_downloadsIcon_001.png")
        .id("downloaded-sprite")
        .scale(.7f)
        .parentAtPos(m_button, Anchor::TopLeft, {12, -12});

    return true;
}

ListMainLevelPage* ListMainLevelPage::create(ListMainLevelLayer* layer) {
    auto ret = new ListMainLevelPage;
    if (!ret->init(layer)) {
        delete ret;
        return nullptr;
    }
    ret->autorelease();
    return ret;
}

void ListMainLevelPage::updateForLevel(GJGameLevel* level) {
    auto gsm = GameStatsManager::get();
    auto glm = GameLevelManager::get();
    m_level = glm->getSavedLevel(level);
    if (!m_level) {
        m_level = level;
    }
    m_titleLabel->setText(m_level->m_levelName);
    m_titleLabel->setTextDirty(true); // No idea why, but if I don't do this then limit label width bugs a bit and grows every time this is called until scale is 1.
    m_creatorLabel->setText(m_level->m_creatorName);
    m_creatorLabel->setTextDirty(true); // Ditto
    auto cBtn = m_creatorLabel->getParent();
    cBtn->setContentSize(m_creatorLabel->getContentSize());
    m_creatorLabel->setPosition(cBtn->getContentSize() / 2);
    updateDiffSprite(m_level);
    m_titleRow->updateLayout();
    bool plat = m_level->isPlatformer();
    m_normProgress->setVisible(!plat);
    m_normLabel->setVisible(!plat);
    m_pracProgress->setVisible(!plat);
    m_pracLabel->setVisible(!plat);
    m_platTime->setVisible(plat);
    m_platPoints->setVisible(plat && m_level->m_bestPoints > 0);
    if (plat) {
        if (m_level->m_bestTime > 0) {
            int secs = m_level->m_bestTime / 1000 % 60;
            int millis = m_level->m_bestTime % 1000;
            int minutes = m_level->m_bestTime / 1000 / 60 % 60;
            int hours = m_level->m_bestTime / 1000 / 3600;
            if (hours > 0) {
                m_platTime->setText(fmt::format("Best Time: {:02d}:{:02d}:{:02d}.{:03d}", hours, minutes, secs, millis));
            } else if (minutes > 0) {
                m_platTime->setText(fmt::format("Best Time: {:02d}:{:02d}.{:03d}", minutes, secs, millis));
            } else {
                m_platTime->setText(fmt::format("Best Time: {:02d}.{:03d}",  secs, millis));
            }
        } else {
            m_platTime->setText("No Best Time");
        }
        m_platPoints->setText(fmt::format(std::locale("en_US.UTF-8"), "Best Points: {:L}", floor(m_level->m_bestPoints / 60.f), m_level->m_bestPoints % 60));
    } else {
        m_normProgress->updateProgress(m_level->m_normalPercent);
        m_pracProgress->updateProgress(m_level->m_practicePercent);
    }
    if (m_level->m_stars > 0) {
        m_starsContainer->setVisible(true);
        m_starsIcon->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName(m_level->isPlatformer() ? "GJ_moonsIcon_001.png" : "GJ_starsIcon_001.png"));
        m_starsLabel->setText(numToString(m_level->m_stars.value()));
        m_starsLabel->setColor(gsm->hasCompletedOnlineLevel(m_level->m_levelID) ? ccColor3B{255, 255, 52} : ccWHITE);
        m_starsContainer->updateLayout();
    } else {
        m_starsContainer->setVisible(false);
    }

    if (m_level->m_stars > 0) {
        m_orbsContainer->setVisible(true);
        m_orbsLabel->setText(fmt::format("{}/{}", gsm->getAwardedCurrencyForLevel(m_level), gsm->getBaseCurrencyForLevel(m_level) * 1.25));
        m_orbsContainer->updateLayout();
    } else {
        m_orbsContainer->setVisible(false);
    }

    for (auto idx = 1; idx <= 3; idx++) {
        auto coin = typeinfo_cast<CCSprite*>(m_coinContainer->getChildByID(fmt::format("coin-icon-{}", idx)));
        if (!coin) continue;
        if (m_level->m_coins >= idx) {
            if (m_level->m_coinsVerified) {
                coin->setColor(gsm->hasUserCoin(m_level->getCoinKey(idx)) ? ccColor3B{255, 255, 255} : ccColor3B{165, 165, 165});
            } else {
                coin->setColor(gsm->hasPendingUserCoin(m_level->getCoinKey(idx)) ? ccColor3B{255, 175, 75} : ccColor3B{165, 113, 48});
            }
            coin->setVisible(true);
        } else {
            coin->setVisible(false);
        }
    }
    m_coinContainer->updateLayout();

    m_loadingCircle->setVisible(false);
    if (!shouldDownload()) {
        auto shader = CCShaderCache::sharedShaderCache()->programForKey(kCCShader_PositionTextureColor);
        m_downloadSprite->setShaderProgram(shader);
    } else {
        auto shader = CCShaderCache::sharedShaderCache()->programForKey("grayscale_program");
        if (!shader) {
            // Genuinely just to initialize robs shader
            auto spr = CCSpriteGrayscale::create("GJ_square_01.png");
            spr->initShader();
            shader = spr->getShaderProgram();
        }
        m_downloadSprite->setShaderProgram(shader);
    }
}

void ListMainLevelPage::updateDiffSprite(GJGameLevel* level) {
    if (level->m_autoLevel) {
        m_diffSprite->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("diffIcon_auto_btn_001.png"));
    } else {
        int diff = level->getAverageDifficulty();
        if (level->m_demon) {
            if (diff < 3) diff += 6;
            else if (diff > 3) diff += 5;
            else diff = 6;
        }
        m_diffSprite->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName(fmt::format("diffIcon_{:02}_btn_001.png", diff).c_str()));
    }

    if (auto particles = m_diffSprite->getChildByID("particles")) particles->removeFromParent();

    auto feat = typeinfo_cast<CCSprite*>(m_diffSprite->getChildByID("featured-sprite"));

    GJFeatureState featureState;

    if (level->m_isEpic >= 3) {
        featureState = GJFeatureState::Mythic;
    } else if (level->m_isEpic == 2) {
        featureState = GJFeatureState::Legendary;
    } else if (level->m_isEpic == 1) {
        featureState = GJFeatureState::Epic;
    } else if (level->m_featured >= 1) {
        featureState = GJFeatureState::Featured;
    } else {
        featureState = GJFeatureState::None;
    }

    switch (featureState) {
        case GJFeatureState::Featured: {
            feat->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("GJ_featuredCoin_001.png"));
            feat->setVisible(true);
            break;
        }
        case GJFeatureState::Epic: {
            feat->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("GJ_epicCoin_001.png"));
            feat->setVisible(true);
            break;
        }
        case GJFeatureState::Legendary: {
            feat->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("GJ_epicCoin2_001.png"));
            feat->setVisible(true);
            break;
        }
        case GJFeatureState::Mythic: {
            feat->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("GJ_epicCoin3_001.png"));
            feat->setVisible(true);
            auto particles = GameToolbox::particleFromString("30a-1a1.3a0.2a20a90a0a10a5a20a20a0a0a8a0a0a0a4a1a0a0a0a0a1a0a1a0a1a0a1a1a0a0a0a0a0.784314a0a1a0a1a0a0.27a0a0.27a0a0a0a0a0a0a0a0a2a1a0a0a0a0a0a0a0.25a0a0a0a0a0a0a0a0a0a0a0", nullptr,false);
            particles->setID("particles");
            particles->setScale(0.9f);
            particles->setZOrder(-1);
            particles->resetSystem();
            m_diffSprite->addChildAtPosition(particles, Anchor::Center);
            for (int i = 0; i < 5; ++i) particles->update(0.15f);
            break;
        }
        default: {
            feat->setVisible(false);
            break;
        }
    }
    m_diffSprite->updateLayout();
}

GJGameLevel* ListMainLevelPage::getLevel() {
    return m_level;
}

void ListMainLevelPage::playStep1() {
    GameManager::get()->m_loadingLevel = true;

    auto progressTimerSpr = Make<CCSprite>::create("loadSprite.png"_spr)
        .color(0, 255, 0);
    m_progressTimer = CCProgressTimer::create(progressTimerSpr);
    m_progressTimer->setType(kCCProgressTimerTypeRadial);
    m_progressTimer->setPercentage(0.f);
    m_button->addChildAtPosition(m_progressTimer, Anchor::Center);

    this->runAction(CCSequence::create(CCDelayTime::create(0.f), CCCallFunc::create(this, callfunc_selector(ListMainLevelPage::playStep2)), 0));
}

void ListMainLevelPage::onPlay() {
    if (m_layer->m_locked) return;
    m_layer->m_scroll->m_touchDisabled = true;
    m_layer->m_locked = true;
    auto fmod = FMODAudioEngine::get();
    fmod->stopAllMusic(true);
    FMODAudioEngine::sharedEngine()->playEffect("playSound_01.ogg", 1.f, 0.f, .3f);
    if (shouldDownload()) {
        m_loadingCircle->setVisible(true);
        m_layer->m_downloading = m_level;
        auto glm = GameLevelManager::get();
        glm->m_levelDownloadDelegate = m_layer;
        glm->saveLevel(m_level);
        glm->downloadLevel(m_level->m_levelID, m_level->m_gauntletLevel, m_level->m_dailyID);
        return;
    }
    playStep1();
}

void ListMainLevelPage::playStep2() {
    FMODAudioEngine::get()->loadMusic(m_level->getAudioFileName(), 1.f, 0.f, 1.f, true, 0, 0, false);

    this->runAction(CCSequence::create(CCDelayTime::create(0.f), CCCallFunc::create(this, callfunc_selector(ListMainLevelPage::playStep3)), 0));
}

void ListMainLevelPage::playStep3() {
    GameManager::get()->m_sceneEnum = 3;
    this->m_playScene = PlayLayer::scene(m_level, true);
    this->m_playScene->getChildByType<PlayLayer>()->setUserFlag("from-lmlp"_spr);
    this->runAction(CCSequence::create(CCDelayTime::create(0.f), CCCallFunc::create(this, callfunc_selector(ListMainLevelPage::loadLevelStep)), 0));
}

void ListMainLevelPage::loadLevelStep() {
    auto playLayer = m_playScene->getChildByType<PlayLayer*>(0);
    playLayer->processCreateObjectsFromSetup();
    m_progressTimer->setPercentage(playLayer->m_loadingProgress * 100.f);

    auto callfunc = callfunc_selector(ListMainLevelPage::loadLevelStep);
    if (1.0 <= playLayer->m_loadingProgress)
        callfunc = callfunc_selector(ListMainLevelPage::playStep4);

    this->runAction(CCSequence::create(CCDelayTime::create(0.f), CCCallFunc::create(this, callfunc), 0));
}

void ListMainLevelPage::playStep4() {
    auto helper = Helper::get();
    helper->m_list = m_layer->m_list;
    helper->m_page = m_layer->m_scroll->m_page;
    GameManager::get()->m_loadingLevel = false;
    CCDirector::get()->replaceScene(CCTransitionFade::create(0.5f, this->m_playScene));
    this->m_playScene = nullptr;
}

bool ListMainLevelPage::shouldDownload() {
    return !GameLevelManager::get()->hasDownloadedLevel(m_level->m_levelID) || m_level->m_levelString.empty();
}
