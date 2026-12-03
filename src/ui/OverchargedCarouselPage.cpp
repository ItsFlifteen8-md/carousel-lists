#include "OverchargedCarouselPage.hpp"

#include <Geode/Geode.hpp>
#include <emerald/make/Make.hpp>
#include <emerald/Prelude.hpp>
#include <emerald/utils/Settings.hpp>

#include "../main.hpp"

using namespace geode::prelude;
using namespace emerald::prelude;

static float calculateScale(int length, int minLength, int maxLength, float minScale, float maxScale) {
    if (length <= minLength) {
        return minScale;
    } else if (length >= maxLength) {
        return maxScale;
    } else {
        float scale = minScale - ((length - minLength) * (minScale - maxScale) / (maxLength - minLength));
        return scale;
    }
}

bool OverchargedCarouselPage::init(ListCarouselLayer* layer) {
    if (!CCLayer::init()) return false;
    m_layer = layer;

    ignoreAnchorPointForPosition(false);
    setAnchorPoint({.5f, .5f});

    m_levelDisplay = Make<NineSlice>::create("square02_001.png")
        .size(135.f, 210.f)
        .id("play-display")
        .opacity(75)
        .parentAtPos(this, Anchor::Center, {-135.5f, 0});

    if (PlatformToolbox::isControllerConnected()) {
        Make<CCSprite>::createFrameName("controllerBtn_Start_001.png")
            .zOrder(10)
            .id("controller-start")
            .zOrder(1)
            .parentAtPos(m_levelDisplay, Anchor::Center, {0, -35.f});
    }

    Make<Label>::create("Level Name", "bigFont.fnt")
        .store(m_titleLabel)
        .id("title-label")
        .breakWords(true)
        .maxWidth(300.f)
        .zOrder(1)
        .align(Label::Alignment::Center)
        .parentAtPos(m_levelDisplay, Anchor::Top, {0, -18.f});

    m_diffSprite = Make<DiffSprite>::create(true)
        .id("difficulty-sprite")
        .scale(.9f)
        .zOrder(1)
        .parentAtPos(m_levelDisplay, Anchor::Center, {0, 30});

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
        .parentAtPos(m_levelDisplay, Anchor::Center, {0.f, -32.f});

    // TODO: Globed player counts? (snippet from overcharged main levels)
    // if (Loader::get()->isModLoaded("dankmeme.globed2")) {
    //     playBtn->setPosition({43, 40});
    //     practiceBtn->setPosition({92, 40});
    // } else {
    //     playBtn->setPosition({43, 50});
    //     practiceBtn->setPosition({92, 50});
    // }

    m_button = Make<Button>::createFrameName("GJ_playBtn2_001.png", [this](auto) {
        m_isPractice = false;
        onPlay();
    })
        .scale(.45f)
        .id("play-button")
        .zOrder(1)
        .parentAtPos(m_levelDisplay, Anchor::Bottom, {-24.3f, 50.f});

    m_practiceBtn = Make<Button>::createFrameName("GJ_practiceBtn_001.png", [this](auto) {
        m_isPractice = true;
        onPlay();
    })
        .scale(.575f)
        .id("practice-button")
        .zOrder(1)
        .parentAtPos(m_levelDisplay, Anchor::Bottom, {24.3f, 50.f});

    Make<Button>::createLabel("Level Author", "goldFont.fnt", [this](auto) {
        if (m_layer->m_locked) return;
        ProfilePage::create(m_level->m_accountID,false)->show();
    })
        .id("creator-label")
        .scale(.7f)
        .withDisplayNodeCast<Label>([this](auto lab) {
            lab
                .store(m_creatorLabel)
                .limitWidth(126 / .7f);
        })
        .zOrder(1)
        .parentAtPos(m_levelDisplay, Anchor::Top, {0.f, -38.f});

    m_starsContainer = Make<CCNode>::create()
        .id("stars-container")
        .anchor(.5f, .5f)
        .children(
            Make<Label>::create("0", "bigFont.fnt")
                .store(m_starsLabel)
                .id("stars-label")
                .scale(.3f),
            Make<CCSprite>::createFrameName("GJ_starsIcon_001.png")
                .store(m_starsIcon)
                .id("stars-icon")
                .scale(.375f)
        )
        .layout(Make<RowLayout>::create()
            .autoScale(false)
            .autoGrow(true)
            .gap(2.5f)
            .align(AxisAlignment::End))
        .zOrder(1)
        .parentAtPos(m_levelDisplay, Anchor::Center, {0, 3});

    m_coinContainer = Make<CCNode>::create()
        .anchor(.5f, .5f)
        .children(
            Make<CCSprite>::createFrameName("GJ_coinsIcon2_001.png").id("coin-icon-1"),
            Make<CCSprite>::createFrameName("GJ_coinsIcon2_001.png").id("coin-icon-2"),
            Make<CCSprite>::createFrameName("GJ_coinsIcon2_001.png").id("coin-icon-3")
        )
        .scale(.75f)
        .layout(Make<RowLayout>::create()
            .autoScale(false)
            .autoGrow(true)
            .gap(1.5f)
            .align(AxisAlignment::End))
        .id("coin-container")
        .zOrder(1)
        .parentAtPos(m_levelDisplay, Anchor::Center, {0.f, -13.f});

    m_orbsContainer = Make<CCNode>::create()
        .id("orbs-container")
        .anchor(1.f, .5f)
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
            .gap(5.f)
            .align(AxisAlignment::Start))
        .zOrder(1)
        .parentAtPos(m_levelDisplay, Anchor::BottomRight, {-6.f, 11.5f});

    auto pregressDisplay = Make<NineSlice>::create("square02_001.png")
        .size(260.f, 70.f)
        .id("progress-display")
        .opacity(75)
        .zOrder(3)
        .parentAtPos(this, Anchor::Center, {70.f, 70.f});

    m_normProgress = Make<ProgressBar>::create(ProgressBar::Style::Solid)
        .id("normal-progress")
        .fillColor(ccColor3B{0, 255, 0})
        .showLabel(true)
        .scale(.7f)
        .parentAtPos(pregressDisplay, Anchor::Center, {0.f, 8.f});
    m_normProgress->showProgressLabel(true);

    m_normLabel = Make<Label>::create("Normal Mode", "bigFont.fnt")
        .id("normal-label")
        .scale(.315f)
        .parentAtPos(pregressDisplay, Anchor::Center, {0.f, 21.f});

    m_pracProgress = Make<ProgressBar>::create(ProgressBar::Style::Solid)
        .id("practice-progress")
        .fillColor(ccColor3B{0, 255, 255})
        .showLabel(true)
        .scale(.7f)
        .parentAtPos(pregressDisplay, Anchor::Center, {0.f, -22.f});

    m_pracLabel = Make<Label>::create("Practice Mode", "bigFont.fnt")
        .id("practice-label")
        .scale(.315f)
        .parentAtPos(pregressDisplay, Anchor::Center, {0.f, -9.f});

    Make<CCNode>::create()
        .anchor(.5f, .5f)
        .id("plat-container")
        .children(
            Make<Label>::create("Best Points: 0", "goldFont.fnt")
                .store(m_platPoints)
                .id("points-label")
                .limitWidth(250.f, .75f),
            Make<Label>::create("Best Time: 00:00.00", "goldFont.fnt")
                .store(m_platTime)
                .id("time-label")
                .limitWidth(250.f, .75f)
        )
        .layout(Make<ColumnLayout>::create()
            .autoScale(false)
            .autoGrow(0))
        .parentAtPos(pregressDisplay, Anchor::Center);

    m_loadingCircle = Make<LoadingSpinner>::create(24.f)
        .id("loading-circle")
        .zOrder(1)
        .parentAtPos(m_levelDisplay, Anchor::BottomLeft, {16.f, 16.f});

    auto extraDisplay = Make<NineSlice>::create("square02_001.png")
        .size(260.f, 130.f)
        .id("extra-display")
        .opacity(75)
        .zOrder(3)
        .parentAtPos(this, Anchor::Center, {70.f, -40.f});

    m_downloadSprite = Make<CCSprite>::createFrameName("GJ_downloadsIcon_001.png")
        .id("downloaded-sprite")
        .scale(.7f)
        .parentAtPos(pregressDisplay, Anchor::TopLeft, {12, -12});

    #define makeCSW(member, mainSong) \
    Make<CustomSongWidget>::create(nullptr, nullptr, false, false, true, mainSong, false, false, 0, false, true) \
        .store(member) \
        .flag("scaled"_spr) \
        .scale(12.f / 15.f) \
        .parentAtPos(extraDisplay, Anchor::Bottom, {0.f, 46.f}); \
    Make(member->getChildByType<CCScale9Sprite>()) /* m_bgSpr is wrong currently */ \
        .color(0, 0, 0, 75)

    makeCSW(m_csw, false);
    makeCSW(m_mlcsw, true);

    m_csw->setID("newgrounds-song-widget");
    m_mlcsw->setID("main-level-song-widget");

    auto statsContainer = Make<NineSlice>::create("square02_001.png")
        .size(240.f, 30.f)
        .id("stats-container")
        .opacity(75)
        .zOrder(3)
    .parentAtPos(extraDisplay, Anchor::Top, {0.f, -25.f});

    m_downloadsContainer = Make<CCNode>::create()
        .id("downloads-container")
        .anchor(0.f, .5f)
        .children(
            Make<CCSprite>::createFrameName("GJ_downloadsIcon_001.png")
                .id("downloads-icon")
                .scale(.7f),
            Make<Label>::create("0", "bigFont.fnt")
                .store(m_downloadsLabel)
                .limitWidth(50.f, .4f)
                .id("downloads-label")
                .scale(.4f)
        )
        .layout(Make<RowLayout>::create()
            .autoScale(false)
            .autoGrow(true)
            .gap(5.f)
            .align(AxisAlignment::Start))
    .parentAtPos(statsContainer, Anchor::Left, {10.f, 0.f});

    m_lengthContainer = Make<CCNode>::create()
        .id("length-container")
        .anchor(.5f, .5f)
        .children(
            Make<CCSprite>::createFrameName("GJ_timeIcon_001.png")
                .id("length-icon")
                .scale(.7f),
            Make<Label>::create("0", "bigFont.fnt")
                .store(m_lengthLabel)
                .id("length-label")
                .scale(.4f)
        )
        .layout(Make<RowLayout>::create()
            .autoScale(false)
            .autoGrow(true)
            .gap(5.f)
            .align(AxisAlignment::Start))
        .parentAtPos(statsContainer, Anchor::Center, {0.f, 0.f});

    m_likesContainer = Make<CCNode>::create()
        .id("likes-container")
        .anchor(1.f, .5f)
        .children(
            Make<CCSprite>::createFrameName("GJ_likesIcon_001.png")
                .id("likes-icon")
                .scale(.7f),
            Make<Label>::create("0", "bigFont.fnt")
                .store(m_likesLabel)
                .limitWidth(42.5f, .4f)
                .id("likes-label")
                .scale(.4f)
        )
        .layout(Make<RowLayout>::create()
            .autoScale(false)
            .autoGrow(true)
            .gap(5.f)
            .align(AxisAlignment::Start))
    .parentAtPos(statsContainer, Anchor::Right, {-10.f, 0.f});

    if (getLoadedSettingFast<"firee.overchargedlevels", "level-preview", bool>(false)) {
        createOMLClipper(m_levelDisplay);
    }

    return true;
}

void OverchargedCarouselPage::updateForLevel(GJGameLevel* level) {
    CarouselPage::updateForLevel(level);

    m_titleLabel->setScale(calculateScale(m_titleLabel->getText().length(), 7, 15, 0.75F, 0.4F));
    m_titleLabel->setLayoutDirty(true);

    auto csw = m_level->m_songID == 0 ? m_mlcsw : m_csw;
    csw->setScale(1.f);
    csw->updateSongObject(m_level->m_songID == 0 ? LevelTools::getSongObject(m_level->m_audioTrack) : SongInfoObject::create(m_level->m_songID));
    csw->updateWithMultiAssets(m_level->m_songIDs, m_level->m_sfxIDs, 0);
    csw->updateSongInfo();
    csw->setScale(12.f / 15.f);
    m_csw->setVisible(csw == m_csw);
    m_mlcsw->setVisible(csw == m_mlcsw);

    m_platPoints->getParent()->updateLayout();

    bool platPercent = m_level->m_normalPercent > 0 && m_level->m_bestTime == 0;
    if (m_level->isPlatformer() && platPercent) {
        m_normLabel->updateAnchoredPosition(Anchor::Center, {0.f, 10.f});
        m_normProgress->updateAnchoredPosition(Anchor::Center, {0.f, -3.f});
    } else {
        m_normLabel->updateAnchoredPosition(Anchor::Center, {0.f, 21.f});
        m_normProgress->updateAnchoredPosition(Anchor::Center, {0.f, 8.f});
    }

    m_lengthLabel->setText(GJGameLevel::lengthKeyToString(m_level->m_levelLength));
    m_lengthContainer->updateLayout();

    m_downloadsLabel->setText(fmt::format(std::locale("en_US.UTF-8"), "{:L}", m_level->m_downloads));
    m_downloadsContainer->updateLayout();

    m_likesLabel->setText(fmt::format(std::locale("en_US.UTF-8"), "{:L}", m_level->m_likes));
    m_likesContainer->updateLayout();
}

void OverchargedCarouselPage::playStep1() {
    GameManager::get()->m_loadingLevel = true;

    auto btn = m_isPractice ? m_practiceBtn : m_button;
    auto progressTimerSpr = Make<CCSprite>::create("loadSpriteOML.png"_spr)
        .color(0, 255, m_isPractice ? 255 : 0);
    m_progressTimer = CCProgressTimer::create(progressTimerSpr);
    m_progressTimer->setScale(.73f / btn->getScale());
    m_progressTimer->setType(kCCProgressTimerTypeRadial);
    m_progressTimer->setPercentage(0.f);
    btn->addChildAtPosition(m_progressTimer, Anchor::Center);

    this->runAction(CCSequence::create(CCDelayTime::create(0.f), CCCallFunc::create(this, callfunc_selector(CarouselPage::playStep2)), 0));
}

void OverchargedCarouselPage::playStep4() {
    if (m_isPractice) m_playScene->getChildByType<PlayLayer>()->togglePracticeMode(true);
    CarouselPage::playStep4();
}

OverchargedCarouselPage* OverchargedCarouselPage::create(ListCarouselLayer* layer) {
    auto ret = new OverchargedCarouselPage;
    if (!ret->init(layer)) {
        delete ret;
        return nullptr;
    }
    ret->autorelease();
    return ret;
}
