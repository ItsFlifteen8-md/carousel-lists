#include "CarouselPage.hpp"

#include <Geode/Geode.hpp>
#include <emerald/make/Make.hpp>
#include <emerald/Prelude.hpp>
#include <emerald/utils/NodeQuery.hpp>
#include <emerald/utils/Settings.hpp>

#include "DiffSprite.hpp"
#include "OverchargedCarouselPage.hpp"
#include "../main.hpp"

using namespace geode::prelude;
using namespace emerald::prelude;

bool CarouselPage::init(ListCarouselLayer* layer) {
    if (!CCLayer::init()) return false;

    ignoreAnchorPointForPosition(false);
    setAnchorPoint({.5f, .5f});
    m_layer = layer;

    m_button = Make<Button>::createNode(Make<NineSlice>::create("square02_001.png").size(340.f, 95.f).opacity(125).id("background").zOrder(1), [this](auto) {
        onPlay();
    })
        .id("play-button")
        .scaleMult(1.1f)
        .parentAtPos(this, Anchor::Center, {0.f, 60.f});

    Make<CCNode>::create()
        .id("title-row")
        .anchor(.5f, .5f)
        .children(
            Make<DiffSprite>::create(false)
                .store(m_diffSprite)
                .id("difficulty-sprite")
                .scale(1.1f)
                .layoutOpts(Make<AxisLayoutOptions>::create().autoScale(false)),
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
        .zOrder(1)
        .parentAtPos(m_button, Anchor::Center, {0, 3.f});

    Make<CCNode>::create()
        .store(m_tagRow)
        .id("tag-row")
        .scale(.85f)
        .anchor(.5f, .5f)
        .children(
            Make<CCSprite>::createFrameName("collaborationIcon_001.png").id("collab-icon"),
            Make<CCSprite>::createFrameName("highObjectIcon_001.png").id("high-obj-icon")
        )
        .layout(Make<RowLayout>::create()
            .autoScale(false)
            .autoGrow(true)
            .gap(3.75f)
            .align(AxisAlignment::Center))
        .zOrder(1)
        .parentAtPos(m_button, Anchor::Bottom, {0.f, 26.f});

    Make<Button>::createLabel("Level Author", "goldFont.fnt", [this](auto) {
        if (m_layer->m_locked) return;
        ProfilePage::create(m_level->m_accountID,false)->show();
    })
        .id("creator-label")
        .scale(.7f)
        .withDisplayNodeCast<Label>([this](auto lab) {
            lab.store(m_creatorLabel);
        })
        .zOrder(1)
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
        .zOrder(1)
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
        .zOrder(1)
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
        .zOrder(1)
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
        .fillColor(ccColor3B{0, 255, 0})
        .showLabel(true)
        .parentAtPos(this, Anchor::Center, {0.f, -30.f});

    m_normLabel = Make<Label>::create("Normal Mode", "bigFont.fnt")
        .id("normal-label")
        .scale(.5f)
        .parentAtPos(this, Anchor::Center, {0.f, -10.f});

    m_pracProgress = Make<ProgressBar>::create(ProgressBar::Style::Solid)
        .id("practice-progress")
        .fillColor(ccColor3B{0, 255, 255})
        .showLabel(true)
        .parentAtPos(this, Anchor::Center, {0.f, -80.f});

    m_pracLabel = Make<Label>::create("Practice Mode", "bigFont.fnt")
        .id("practice-label")
        .scale(.5f)
        .parentAtPos(this, Anchor::Center, {0.f, -60.f});

    m_loadingCircle = Make<LoadingSpinner>::create(24.f)
        .id("loading-circle")
        .zOrder(1)
        .parentAtPos(m_button, Anchor::Top, {0, -16.f});

    m_downloadSprite = Make<CCSprite>::createFrameName("GJ_downloadsIcon_001.png")
        .id("downloaded-sprite")
        .scale(.7f)
        .zOrder(1)
        .parentAtPos(m_button, Anchor::TopLeft, {12, -12});

    if (getLoadedSettingFast<"firee.overchargedlevels", "level-preview", bool>(false)) {
        createOMLClipper(m_button);
    }

    return true;
}

CarouselPage* CarouselPage::create(ListCarouselLayer* layer) {
    auto ret = new CarouselPage;
    if (!ret->init(layer)) {
        delete ret;
        return nullptr;
    }
    ret->autorelease();
    return ret;
}

void CarouselPage::updateForLevel(GJGameLevel* level) {
    bool same = m_level ? m_level->m_levelID == level->m_levelID : false;
    auto gsm = GameStatsManager::get();
    auto glm = GameLevelManager::get();

    m_level = glm->getSavedLevel(level);
    if (!m_level) {
        m_level = level;
        glm->saveLevel(m_level);
    } else {
        if (m_level->m_levelName.empty()) m_level->m_levelName = level->m_levelName;
    }

    m_titleLabel->setText(m_level->m_levelName);
    m_titleLabel->setTextDirty(true); // No idea why, but if I don't do this then limit label width bugs a bit and grows every time this is called until scale is 1.
    m_titleLabel->updateLayout();

    m_creatorLabel->setText(m_level->m_creatorName);
    m_creatorLabel->setTextDirty(true); // Ditto
    auto cBtn = m_creatorLabel->getParent();
    cBtn->setContentSize(m_creatorLabel->getContentSize());
    m_creatorLabel->setPosition(cBtn->getContentSize() / 2);

    m_diffSprite->updateWithLevel(m_level);
    m_titleLabel->getParent()->updateLayout();

    bool plat = m_level->isPlatformer();
    bool platPercent = m_level->m_normalPercent > 0 && m_level->m_bestTime == 0;

    m_normProgress->setVisible(!plat || platPercent);
    m_normLabel->setVisible(!plat || platPercent);

    m_pracProgress->setVisible(!plat);
    m_pracLabel->setVisible(!plat);

    m_platTime->setVisible(plat && !platPercent);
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
        } else if (platPercent) {
            m_normProgress->updateProgress(m_level->m_normalPercent);
            m_normLabel->setText("Best Run");
        } else {
            m_platTime->setText("No Best Time");
        }
        m_platPoints->setText(fmt::format(std::locale("en_US.UTF-8"), "Best Points: {:L}", m_level->m_bestPoints));
    } else {
        m_normLabel->setText("Normal Mode");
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
            shader = spr->getShaderProgram();
        }
        m_downloadSprite->setShaderProgram(shader);
    }

    NodeQuery(m_tagRow).id("high-obj-icon")->setVisible(m_level->m_objectCount > 40000);
    NodeQuery(m_tagRow).id("collab-icon")->setVisible(m_level->m_originalLevel != 0);
    m_tagRow->updateLayout();

    if (getLoadedSettingFast<"firee.overchargedlevels", "level-preview", bool>(false) && !same && m_clippingNode) {
        if (m_omlLevelBG) {
            m_omlLevelBG->cancelLoad();
            m_omlLevelBG->removeFromParent();
        }
        auto size = m_clippingNode->getContentSize();
        m_omlLevelBG = LazySprite::create(size);
        m_omlLevelBG->setAutoResize(true);
        m_omlLevelBG->setOpacity(150);
        m_omlLevelBG->getChildByType<LoadingSpinner>()->setScale(.4f);
        m_clippingNode->addChildAtPosition(m_omlLevelBG, Anchor::BottomLeft, {15.f, 0});
        m_omlLevelBG->setLoadCallback([this](auto res) {
            if (res.isOk()) {
                m_omlLevelBG->runAction(CallFuncExt::create([this] {
                    m_omlLevelBG->setScale(std::max(
                        m_clippingNode->getContentWidth() / m_omlLevelBG->getContentWidth(),
                        m_clippingNode->getContentHeight() / m_omlLevelBG->getContentHeight()
                    ) * 1.25f);
                    m_omlLevelBG->setOpacity(150);
                }));
            }
        });
        // new api will use https://api.levelthumbnails.com/v2/thumbnail/{id}/low
        m_omlLevelBG->loadFromUrl(fmt::format("https://levelthumbs.prevter.me/thumbnail/{}/small", m_level->m_levelID));

        auto moveAround = CCSequence::create(
            CCEaseInOut::create(CCMoveBy::create(1.5f, ccp(0, 3)), 2.0f),
            CCEaseInOut::create(CCMoveBy::create(1.5f, ccp(0, -3)), 2.0f),
            nullptr
        );
        m_omlLevelBG->runAction(CCRepeatForever::create(moveAround));
        // https://levelthumbs.prevter.me/thumbnail/<ID>/small
    }
}

GJGameLevel* CarouselPage::getLevel() {
    return m_level;
}

void CarouselPage::playStep1() {
    GameManager::get()->m_loadingLevel = true;

    Make<CCSprite>::create("loadSpriteBorder.png"_spr)
        .zOrder(1)
        .parentAtPos(m_button, Anchor::Center);

    auto progressTimerSpr = Make<CCSprite>::create("loadSprite.png"_spr)
        .color(0, 255, 0);
    m_progressTimer = Make<CCProgressTimer>::create(progressTimerSpr)
        .type(kCCProgressTimerTypeRadial)
        .percent(0.f)
        .zOrder(1)
        .parentAtPos(m_button, Anchor::Center);

    this->runAction(CCSequence::create(CCDelayTime::create(0.f), CCCallFunc::create(this, callfunc_selector(CarouselPage::playStep2)), 0));
}

void CarouselPage::onPlay() {
    if (m_layer->m_locked) return;

    bool download = shouldDownload();
    if (download && Helper::get()->m_downloadLock > 0) {
        Notification::create(fmt::format("You need to wait {} more seconds\nbefore trying to download again.", Helper::get()->m_downloadLock))->show();
        return;
    }

    auto gm = GameManager::get();

    if (!gm->getGameVariable(GameVar::DisableSongAlert) &&
       m_level->m_songID > 0 && !m_showedSongWarning &&
       !MusicDownloadManager::sharedState()->isSongDownloaded(m_level->m_songID)) {
        createQuickPopup(
            "No Song",
            fmt::format("This level uses a <cl>custom song</c> that has not been <cg>downloaded</c> yet.\n"
                "Do you want to play without music?\n{}",
                typeinfo_cast<OverchargedCarouselPage*>(this) ?
                    "<cy>Download using the widget on the right.</c>" :
                    "<cy>Download by pressing the song name at the bottom of the screen.</c>"),
            "Cancel",
            "Play",
            [this](auto, bool second) {
                if (second) {
                    m_showedSongWarning = true;
                    onPlay();
                }
            });
        return;
    }

    if (m_level->m_coins > 0 && !m_level->m_coinsVerified && !gm->getGameVariable(GameVar::ShownCoinDisclaimer)) {
        gm->setGameVariable(GameVar::ShownCoinDisclaimer, true);
        FLAlertLayer::create("Unverified Coins",
            "This level contains <cr>unverified</c> user coins (bronze).\n"
            "The coins will not count until they become <cg>verified</c> (silver).", "OK")->show();
        return;
    }

    if (!m_level->m_platformerSave.empty() &&
        (m_level->m_platformerSaveLevelVersion != m_level->m_levelVersion ||
         m_level->m_platformerSaveFormatVersion != 4)) {
        m_level->clearPlatformerSave();
    }

    if (!m_loadPlatformerSave && !m_level->m_platformerSave.empty()) {
        createQuickPopup(
            "Load Save",
            "There is a <cg>saved</c> <cy>checkpoint</c> for this level.\nDo you want to <cl>load</c> it?",
            "New Game", "Load Save",
            [this](auto, bool btn2) {
                m_level->m_highObjectsEnabled = true;
                if (btn2) {
                    m_loadPlatformerSave = true;
                } else {
                    m_level->clearPlatformerSave();
                }
                onPlay();
            }
        )->addCloseButton();
        return;
    }

    if (!gm->getGameVariable(GameVar::DisableHighObjectAlert) && m_level->m_objectCount > 40000 && !m_level->m_highObjectsEnabled) {
        auto text = m_level->m_objectCount > 80000 ?
            "This level has a <co>high object</c> count and can be <cr>unstable</c> on some devices. This may effect <cg>performance</c>, <cl>load time</c> etc." :
            "This level has a <cr>VERY HIGH object</c> count and can be <cr>unstable</c> on some devices. This may effect <cg>performance</c>, <cl>load time</c> etc.";
        createQuickPopup("High Objects", text, "Cancel", "Play", [this] (auto, auto btn2) {
            if (btn2) {
                m_level->m_highObjectsEnabled = true;
                onPlay();
            }
        });
        return;
    }


    m_layer->m_scroll->m_touchDisabled = true;
    m_layer->m_locked = true;
    auto fmod = FMODAudioEngine::get();
    fmod->stopAllMusic(true);
    fmod->playEffect("playSound_01.ogg", 1.f, 0.f, .3f);
    if (download) {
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

void CarouselPage::playStep2() {
    FMODAudioEngine::get()->loadMusic(m_level->getAudioFileName(), 1.f, 0.f, 1.f, true, 0, 0, false);

    this->runAction(CCSequence::create(CCDelayTime::create(0.f), CCCallFunc::create(this, callfunc_selector(CarouselPage::playStep3)), 0));
}

void CarouselPage::playStep3() {
    GameManager::get()->m_sceneEnum = 3;
    this->m_playScene = PlayLayer::scene(m_level, true);
    this->m_playScene->getChildByType<PlayLayer>()->setUserFlag("from-lmlp"_spr);
    this->runAction(CCSequence::create(CCDelayTime::create(0.f), CCCallFunc::create(this, callfunc_selector(CarouselPage::loadLevelStep)), 0));
}

void CarouselPage::loadLevelStep() {
    auto playLayer = m_playScene->getChildByType<PlayLayer*>(0);
    playLayer->processCreateObjectsFromSetup();
    m_progressTimer->setPercentage(playLayer->m_loadingProgress * 100.f);

    auto callfunc = callfunc_selector(CarouselPage::loadLevelStep);
    if (1.0 <= playLayer->m_loadingProgress) {
        callfunc = callfunc_selector(CarouselPage::playStep4);
    }

    this->runAction(CCSequence::create(CCDelayTime::create(0.f), CCCallFunc::create(this, callfunc), 0));
}

void CarouselPage::playStep4() {
    auto helper = Helper::get();
    helper->m_list = m_layer->m_list;
    helper->m_page = m_layer->m_scroll->m_page;
    GameManager::get()->m_loadingLevel = false;
    CCDirector::get()->replaceScene(CCTransitionFade::create(0.5f, this->m_playScene));
    this->m_playScene = nullptr;
}

bool CarouselPage::shouldDownload() {
    return !GameLevelManager::get()->hasDownloadedLevel(m_level->m_levelID) || m_level->m_levelString.empty();
}

void CarouselPage::createOMLClipper(CCNode* node) {
    m_clippingNode = Make<CCClippingNode>::create()
        .size(node->getContentSize())
        .anchor({0.5, 0.5})
        .id("background");

    auto mask2 = Make<NineSlice>::create("square02_001.png")
        .anchor({0.5, 0.5})
        .size(node->getContentSize());
    m_clippingNode->setStencil(mask2);
    m_clippingNode->setAlphaThreshold(0.05f);
    node->addChildAtPosition(m_clippingNode, Anchor::Center);

    node->updateLayout();
    m_clippingNode->setAnchorPoint({0, 0});
}