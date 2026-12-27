#include "ListCarouselLayer.hpp"

#include <Geode/Geode.hpp>
#include <emerald/Prelude.hpp>
#include <emerald/make/Make.hpp>
#include <emerald/utils/NodeQuery.hpp>
#include <emerald/utils/Settings.hpp>

#include "CarouselPage.hpp"
#include "OverchargedCarouselPage.hpp"
#include "SongWidgetPopup.hpp"
#include "../main.hpp"

using namespace geode::prelude;
using namespace emerald::prelude;

static void cloneList(ListCarouselLayer* layer, InfoLayer* il) {
    if (layer->m_locked) return;
    layer->m_locked = true;
    il->setKeypadEnabled(false);
    GameManager::sharedState()->m_sceneEnum = 14;
    auto glm = GameLevelManager::get();
    auto newList = glm->createNewLevelList();
    glm->m_returnToLocalLevels = true;
    newList->m_difficulty = layer->m_list->m_difficulty;
    newList->m_listDesc = layer->m_list->m_listDesc;
    newList->duplicateListLevels(layer->m_list);
    newList->m_listName = layer->m_list->m_listName + " 2";
    newList->m_original = layer->m_list->m_original ? layer->m_list->m_original : layer->m_list->m_listID;
    CCDirector::get()->replaceScene(CCTransitionFade::create(0.5, LevelListLayer::scene(newList)));
}

// this probably would be an inherited label but i cba to remake the ctor
static InfoLayer* createListInfoPopup(ListCarouselLayer* layer) {
    auto il = InfoLayer::create(nullptr, nullptr, layer->m_list, nullptr);
    il->setUserFlag("modified"_spr);
    auto rm = il->m_mainLayer->getChildByID("refresh-menu");
    // Make<CCMenuItemSpriteExtra>::createFrameName("GJ_duplicateBtn_001.png", .6f, [layer = Ref(layer), il = Ref(il)](auto) {
    //     if (layer->m_locked) return;
    //     createQuickPopup("Clone List", "Create a <cl>copy</c> of this <cl>list</c>?", "No", "Yes", [layer, il](auto, bool yes) {
    //         if (yes) {
    //             cloneList(layer, il);
    //         }
    //     });
    // })
    //     .id("copy-button"_spr)
    //     .parent(rm);

    bool hasLiked = GameLevelManager::get()->hasLikedItemFullCheck(LikeItemType::LevelList, layer->m_list->m_listID, 0);

    Make<CCMenuItemSpriteExtra>::createFrameName(hasLiked ? "GJ_like2Btn2_001.png" : "GJ_like2Btn_001.png", .6f, [layer](auto) {
        if (layer->m_locked) return;
        auto po = LikeItemLayer::create(LikeItemType::LevelList, layer->m_list->m_listID, 0);
        po->m_likeDelegate = layer;
        po->show();
    })
        .id("like-button"_spr)
        .enabled(!hasLiked)
        .parent(rm);

    Make<CCMenuItemSpriteExtra>::createFrameName("GJ_backBtn_001.png", .55f, [layer = Ref(layer), il = Ref(il)](auto) {
        if (layer->m_locked) return;
        CCDirector::get()->pushScene(CCTransitionFade::create(.5f, LevelListLayer::scene(layer->m_list)));
    })
        .id("vanilla-button"_spr)
        .parent(rm);

    rm->updateLayout();

    return il;
}

static InfoLayer* createLevelInfoPopup(ListCarouselLayer* layer) {
    auto level = typeinfo_cast<CarouselPage*>(layer->m_scroll->getPage(layer->m_scroll->m_page))->getLevel();
    auto il = InfoLayer::create(level, nullptr, nullptr, nullptr);
    il->setUserFlag("modified"_spr);
    auto rm = il->m_mainLayer->getChildByID("refresh-menu");

    bool hasLiked = GameLevelManager::get()->hasLikedItemFullCheck(LikeItemType::Level, level->m_levelID, 0);

    Make<CCMenuItemSpriteExtra>::createFrameName(hasLiked ? "GJ_like2Btn2_001.png" : "GJ_like2Btn_001.png", .6f, [layer, level](auto) {
        if (layer->m_locked) return;
        auto po = LikeItemLayer::create(LikeItemType::Level, level->m_levelID, 0);
        po->m_likeDelegate = layer;
        po->show();
    })
        .id("like-button"_spr)
        .enabled(!hasLiked)
        .parent(rm);

    Make<CCMenuItemSpriteExtra>::createFrameName("GJ_levelLeaderboardBtn_001.png", .6f, [layer, level](auto) {
        if (layer->m_locked) return;
        LevelLeaderboard::create(level,
            static_cast<LevelLeaderboardType>(GameManager::get()->getIntGameVariable(GameVar::LeaderboardType)),
            static_cast<LevelLeaderboardMode>(GameManager::get()->getIntGameVariable(GameVar::LeaderboardMode))
        )->show();
    })
        .id("leaderboard-button"_spr)
        .parent(rm);

    rm->updateLayout();

    return il;
}

static Make<CCNode> makeStatContainer(std::string id, const char* sprite, std::string str) {
    return Make<CCNode>::create()
        .anchor(.5, .5)
        .id(std::move(id))
        .children(
            Make<Label>::create(std::move(str), "bigFont.fnt")
                .scale(.4f)
                .id("label"),
            Make<CCSprite>::createFrameName(sprite)
                .scale(.8f)
                .id("icon")
        )
        .layout(Make<ColumnLayout>::create()
            .autoScale(false)
            .autoGrow(0));
}

ListCarouselLayer::~ListCarouselLayer() {
    auto gm = GameLevelManager::get();
    if (gm->m_levelDownloadDelegate == this) gm->m_levelDownloadDelegate = nullptr;
}

bool ListCarouselLayer::init(GJLevelList* list, int page) {
    if (!CCLayer::init()) return false;

    setID("ListMainLevelLayer"_spr);
    setAnchorPoint({0.f, 0.f});
    ignoreAnchorPointForPosition(false);
    setKeyboardEnabled(true);
    setKeypadEnabled(true);
    setTouchEnabled(true);
    m_list = list;

    m_lastPage = page;

    m_bg = Make(createLayerBG())
        .id("background")
        .anchor(.5f, .5f)
        .parentAtPos(this, Anchor::Center);

    m_ground = Make<GJGroundLayer>::create(GameManager::get()->m_loadedGroundID, 1)
        .id("ground-layer")
        .parentAtPos(this, Anchor::BottomLeft, {0.f, 50.f});

    Make<Label>::create(list->m_listName, "bigFont.fnt")
        .id("title-label")
        .zOrder(2)
        .limitWidth(340.f, .75f)
        .childAtPos(Make<Button>::createFrameName("GJ_infoIcon_001.png", [this](auto) {
            if (m_locked) return;
            createListInfoPopup(this)->show();
        })
            .id("list-info-button")
            .scale(.6f),
            Anchor::TopRight, {5.f, -8.f})
        .parentAtPos(this, Anchor::Top, {0.f, -12.5f});

    Make<Button>::createLabel(list->m_creatorName, "goldFont.fnt", [this](auto) {
        if (m_locked) return;
        ProfilePage::create(m_list->m_accountID,false)->show();
    })
        .zOrder(2)
        .id("creator-label")
        .scale(.75f)
        .parentAtPos(this, Anchor::Top, {0.f, -35.f});

    Make<Button>::createFrameName("GJ_arrow_01_001.png", [this](auto) {
        if (m_locked) return;
        keyBackClicked();
    })
        .zOrder(2)
        .id("back-button")
        .parentAtPos(this, Anchor::TopLeft, {25.f, -22.f});

    Make<Button>::createFrameName("GJ_infoIcon_001.png", [this](auto) {
        if (m_locked) return;
        if (!m_scroll) return;
        LevelStatsInfoPopup::create(typeinfo_cast<CarouselPage*>(m_scroll->getPage(m_scroll->m_page))->getLevel())->show();
    })
        .zOrder(2)
        .id("level-info-button")
        .parentAtPos(this, Anchor::TopRight, {-25.f, -25.f});

    Make<CCNode>::create()
        .id("top-left-column")
        .anchor(.5f, .5f)
        .size(40.f, 85.f)
        .zOrder(2)
        .child(makeStatContainer("downloads-container", "GJ_downloadsIcon_001.png", numToAbbreviatedString(list->m_downloads)))
        .child(makeStatContainer("likes-container", "GJ_likesIcon_001.png", numToAbbreviatedString(list->m_likes)))
        .layout(Make<SimpleColumnLayout>::create()
            .dir(AxisDirection::TopToBottom)
            .gap(8.2f))
        .parentAtPos(this, Anchor::Left, {25.f, 72.5f});

    Make<CCNode>::create()
        .id("bottom-left-column")
        .anchor(.5f, .5f)
        .size(40.f, 90.f)
        .zOrder(2)
        .child(makeStatContainer("completions-container", "GJ_completesIcon_001.png", fmt::format("{}/{}", m_list->completedLevels(), m_list->totalLevels()))
            .zOrder(2))
        .layout(Make<SimpleColumnLayout>::create()
            .dir(AxisDirection::TopToBottom)
            .gap(19.7f))
        .parentAtPos(this, Anchor::Left, {25.f, -81.75f});

    Make<CCNode>::create()
        .id("bottom-right-column")
        .anchor(.5f, .5f)
        .size(35.f, 75.f)
        .zOrder(2)
        .child(Make<Button>::createFrameName("sideBtn_chat_001.png", [this](auto) {
            if (m_locked) return;
            if (!m_scroll) return;
            createLevelInfoPopup(this)->show();
        })
            .id("comments-button"))
        .child(Make<Button>::createFrameName("GJ_optionsBtn_001.png", [this](auto) {
            if (m_locked) return;
            if (!m_scroll) return;
            GameLevelOptionsLayer::create(typeinfo_cast<CarouselPage*>(m_scroll->getPage(m_scroll->m_page))->getLevel())->show();
        })
            .scale(.53f)
            .id("settings-button"))
        .layout(Make<SimpleColumnLayout>::create()
            .dir(AxisDirection::TopToBottom)
            .gap(11.5f))
        .parentAtPos(this, Anchor::Right, {-25.f, -75.f});

    auto tr = Make<CCNode>::create()
        .id("top-right-column")
        .anchor(.5f, .5f)
        .size(35.f, 75.f)
        .zOrder(2)
        .child(Make<Button>::createFrameName("sideBtn_death_001.png", [this](auto) {
            if (m_locked) return;
            if (!m_scroll) return;
            DeathTrackerPopup::create(typeinfo_cast<CarouselPage*>(m_scroll->getPage(m_scroll->m_page))->getLevel())->show();
        })
            .id("death-tracker-button"))
            .child(Make<Button>::createFrameName(m_list->m_favorite ? "gj_heartOn_001.png" : "gj_heartOff_001.png", [this](auto btn) {
                if (m_locked) return;
                m_list->m_favorite = !m_list->m_favorite;
                if (m_list->m_favorite) GameLevelManager::get()->saveLevelList(m_list);
                else GameLevelManager::get()->deleteLevelList(m_list);
                typeinfo_cast<CCSprite*>(btn->getDisplayNode())->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName(m_list->m_favorite ? "gj_heartOn_001.png" : "gj_heartOff_001.png"));
            })
            .id("favorite-button"))
        .layout(Make<SimpleColumnLayout>::create()
            .dir(AxisDirection::TopToBottom)
            .gap(11.5f))
        .parentAtPos(this, Anchor::Right, {-25.f, 75.f});

    Make<Button>::createFrameName("GJ_updateBtn_001.png", [this](auto) {
        if (m_locked) return;
        if (!m_scroll) return;
        m_lastPage = m_scroll->m_page;
        m_scroll->removeFromParent();
        m_scroll = nullptr;

        fetchLevels();
    })
        .zOrder(2)
        .scale(.6f)
        .id("reload-button")
        .parentAtPos(this, Anchor::BottomRight, {-25.f, 25.f});

    if (m_list->m_diamonds > 0 && !GameStatsManager::get()->hasClaimedListReward(m_list)) {
        CCSprite* claimSpr;
        if (list->completedLevels() < list->m_levelsToClaim) {
            claimSpr = CCSpriteGrayscale::createWithSpriteFrameName("GJ_rewardBtn_001.png");
            claimSpr->setColor(ccColor3B{175, 175, 175});
        } else {
            claimSpr = CCSprite::createWithSpriteFrameName("GJ_rewardBtn_001.png");
        }
        claimSpr->setScale(.6f);
        Make<Button>::createNode(claimSpr, [list, this](auto btn) {
            if (m_locked) return;
            if (list->completedLevels() < list->m_levelsToClaim) {
                int c = list->m_levelsToClaim - list->completedLevels();
                auto layer = DialogLayer::create(DialogObject::create("The Mechanic",
                    fmt::format("Complete <co>{}</c> more <cg>{}</c> from this <cl>list</c> to claim the <cy>reward</c>!", c, c == 1 ? "level" : "levels"),
                    37, 1.f, false,ccWHITE), 4);
                layer->addToMainScene();
                layer->updateChatPlacement(DialogChatPlacement::Center);
                layer->animateIn(DialogAnimationType::FromCenter);
                return;
            }
            GameStatsManager::get()->claimListReward(list);
            FMODAudioEngine::get()->playEffect("gold02.ogg");

            auto crl = CurrencyRewardLayer::create(0, 0, 0, list->m_diamonds, CurrencySpriteType::Diamond, 0,
                CurrencySpriteType::Diamond, 0, btn->getPosition(), CurrencyRewardType::Default, 0,1);
            addChild(crl, 14);
            btn->removeFromParent();
        })
            .onlyIf(list->m_levelsToClaim > list->completedLevels(), [list](auto self) {
                self.childAtPos(Make<Label>::create(fmt::format("{}/{}", list->completedLevels(), list->m_levelsToClaim), "bigFont.fnt")
                    .id("remaining-label")
                    .scale(.4f),
                    Anchor::Top, {0.f, 7.5f});
                Make<CCProgressTimer>::create(CCSprite::createWithSpriteFrameName("GJ_rewardBtn_001.png"))
                    .type(kCCProgressTimerTypeBar)
                    .midpoint(CCPoint{.5, 1})
                    .scale(.6f)
                    .percent(list->completedLevels() / list->m_levelsToClaim * 100.f)
                    .parentAtPos(self, Anchor::Center);
            })
            .zOrder(2)
            .childAtPos(Make<CCNode>::create()
                .children(
                    Make<Label>::create(numToString(list->m_diamonds), "bigFont.fnt")
                        .id("diamonds-label")
                        .scale(.4f),
                    Make<CCSprite>::createFrameName("diamond_small01_001.png")
                        .id("diamonds-icon")
                )
                .anchor(.5, 1)
                .layout(Make<RowLayout>::create()
                    .autoGrow(0.f)
                    .autoScale(false)
                    .gap(0.f))
                .id("reward-container"),
                Anchor::Bottom, {0, -1})
            .id("claim-button")
            .parent(bl);
        bl.updateLayout();
            // .parentAtPos(this, Anchor::Left, {25.f, -110.f});
    }

    Make<Button>::createFrameName("navArrowBtn_001.png", [this](auto) {
        if (m_locked) return;
        if (!m_scroll) return;
        m_scroll->moveToPage(m_scroll->m_page - 1);
    })
        .zOrder(2)
        .id("left-button")
        .withDisplayNodeCast<CCSprite>([](auto node) {
            node.flipX(true);
        })
        .parentAtPos(this, Anchor::Left, {25.f, 0.f});

    Make<Button>::createFrameName("navArrowBtn_001.png", [this](auto) {
        if (m_locked) return;
        if (!m_scroll) return;
        m_scroll->moveToPage(m_scroll->m_page + 1);
    })
        .zOrder(2)
        .id("right-button")
        .parentAtPos(this, Anchor::Right, {-25.f, 0.f});

    Make<Button>::createLabel("Song Name", "bigFont.fnt", [this](auto) {
        if (m_locked) return;
        if (!m_scroll) return;
        SongWidgetPopup::create(typeinfo_cast<CarouselPage*>(m_scroll->getPage(m_lastPage))->getLevel())->show();
        Mod::get()->setSavedValue("seen-songs", true);
        if (m_dlSongsSpr) {
            m_dlSongsSpr->removeFromParent();
            m_dlSongsSpr = nullptr;
        }
        m_musicLabel->setLimitLabelWidth(850.f);
        auto mBtn = m_musicLabel->getParent();
        mBtn->setContentSize(m_musicLabel->getScaledContentSize());
        m_musicLabel->setPosition(mBtn->getContentSize() / 2);
    })
        .withDisplayNodeCast<Label>([this](auto node) {
            node.limitWidth(850.f)
                .store(m_musicLabel);
        })
        .zOrder(2)
        .id("music-label")
        .scale(.5f)
        .parentAtPos(this, Anchor::Bottom, {0.f, 35.f});

    if (!Mod::get()->getSavedValue("seen-songs", false)) {
        Make<CCSprite>::createFrameName("downloadSongs.png"_spr)
            .store(m_dlSongsSpr)
            .anchor(0, 0.5)
            .id("download-songs-sprite")
            .parentAtPos(this, Anchor::Bottom, {m_musicLabel->getParent()->getScaledContentWidth() / 2 + 3, 35.f});
        m_musicLabel->setLimitLabelWidth(550.f);
    }

    m_locked = true;

    if (getLoadedSettingFast<"firee.overchargedlevels", "enabled", bool>(false) &&
        getLoadedSettingFast<"firee.overchargedlevels", "overcharge-menu", bool>(false)) {
        m_ground->setPositionY(35);
        m_musicLabel->getParent()->setVisible(false);
        if (m_dlSongsSpr) m_dlSongsSpr->setVisible(false);
    }

    fetchLevels();

    return true;
}

void ListCarouselLayer::onEnter() {
    CCLayer::onEnter();
    // no more crash when downloading the level via the original list page :P
    if (!m_firstView && m_scroll) {
        m_scroll->moveToPage(m_scroll->m_page);
    }
    m_firstView = false;
}

void ListCarouselLayer::keyDown(enumKeyCodes key, double x) {
    if (m_locked) return;
    CCLayer::keyDown(key, x);
    if (!m_scroll) return;
    if (key == KEY_Left || key == CONTROLLER_Left) m_scroll->moveToPage(m_scroll->m_page - 1);
    else if (key == KEY_Right || key == CONTROLLER_Right) m_scroll->moveToPage(m_scroll->m_page + 1);
    else if (key == KEY_Space || key == CONTROLLER_A) typeinfo_cast<CarouselPage*>(m_scroll->getPage(m_scroll->m_page))->onPlay();
}

void ListCarouselLayer::keyBackClicked() {
    if (m_locked) return;
    CCLayer::keyBackClicked();
    CCDirector::get()->popSceneWithTransition(.5f, kPopTransitionFade);
}

void ListCarouselLayer::updatePageWithObject(CCObject* layer, CCObject* object) {
    auto level = typeinfo_cast<GJGameLevel*>(object);
    if (!level) return;
    auto page = typeinfo_cast<CarouselPage*>(layer);
    page->updateForLevel(level);
    if (!m_scroll) return;
    if (m_lastPage != m_scroll->m_page) {
        m_lastPage = m_scroll->m_page;
        m_musicLabel->setText(level->getSongName());
        m_musicLabel->setColor(page->m_level->m_songID == 0 ? ccWHITE : ccColor3B{255, 130, 255});
        auto mBtn = m_musicLabel->getParent();
        mBtn->setContentSize(m_musicLabel->getScaledContentSize());
        m_musicLabel->setPosition(mBtn->getContentSize() / 2);
        if (m_dlSongsSpr) m_dlSongsSpr->updateAnchoredPosition(Anchor::Bottom, {mBtn->getScaledContentWidth() / 2 + 3, 35.f});
    }
}

int ListCarouselLayer::getPageCount() {
    return m_list->m_levels.size();
}

void ListCarouselLayer::scrollLayerMoved(CCPoint position) {
    float pagePosition = -position.x / getContentWidth();
    int pageCount = getPageCount();

    while (pagePosition < 0.0f) {
        pagePosition += pageCount;
    }

    int pageFloor = std::floor(pagePosition);

    int currentPage = pageFloor % pageCount;
    int nextPage = currentPage + 1;
    if (nextPage == pageCount) nextPage = 0;

    float progress = pagePosition - pageFloor;
    ccColor3B color = getColorValue(currentPage, nextPage, progress);

    m_bg->setColor(color);

    m_ground->updateGround01Color({
        static_cast<GLubyte>(color.r * 0.8f),
        static_cast<GLubyte>(color.g * 0.8f),
        static_cast<GLubyte>(color.b * 0.8f)
    });

    m_ground->updateGround02Color({
        static_cast<GLubyte>(color.r * 0.9f),
        static_cast<GLubyte>(color.g * 0.9f),
        static_cast<GLubyte>(color.b * 0.9f)
    });
}

void ListCarouselLayer::levelDownloadFinished(GJGameLevel* level) {
    LevelDownloadDelegate::levelDownloadFinished(level);
    auto page = getPageForLevel(m_downloading);
    page->updateForLevel(level);
    m_downloading = nullptr;
    GameLevelManager::get()->m_levelDownloadDelegate = nullptr;
    page->playStep1();
}

void ListCarouselLayer::levelDownloadFailed(int response) {
    Notification::create(fmt::format("Failed to download {}, response {}.\nWait 15 seconds before trying to download another level.", m_downloading ? m_downloading->m_levelName : "(unknown)", response))->show();
    auto page = getPageForLevel(m_downloading);
    page->m_loadingCircle->setVisible(false);
    m_downloading = nullptr;
    GameLevelManager::get()->m_levelDownloadDelegate = nullptr;
    m_locked = false;
    m_scroll->m_touchDisabled = false;
    auto gm = GameManager::get();
    gm->fadeInMenuMusic();

    gm->stopActionByTag(309309309);
    Helper::get()->m_downloadLock = 15;
    auto action = CCRepeat::create(CCSequence::createWithTwoActions(
        CallFuncExt::create([] {
            Helper::get()->m_downloadLock--;
        }),
        CCDelayTime::create(1.f)),
    15);
    action->setTag(309309309);
    OverlayManager::get()->runAction(action);
}

void ListCarouselLayer::loadLevelsFinished(CCArray* levels, char const* key, int type) {
    auto glm = GameLevelManager::get();
    glm->m_levelManagerDelegate = nullptr;

    auto pageArr = CCArray::create();
    for (int i = 0; i < 3; i++) {
        if (getLoadedSettingFast<"firee.overchargedlevels", "enabled", bool>(false) &&
            getLoadedSettingFast<"firee.overchargedlevels", "overcharge-menu", bool>(false)) {
            pageArr->addObject(OverchargedCarouselPage::create(this));
        } else {
            pageArr->addObject(CarouselPage::create(this));
        }
    }

    m_scroll = Make<BoomScrollLayer>::create(pageArr, 0, true, levels, this)
        .zOrder(1)
        .id("scroll-layer")
        .parent(this);
    m_scroll->instantMoveToPage(m_lastPage);
    m_scroll->setPagesIndicatorPosition({getContentWidth() / 2.f, 15.f});
    m_scroll->m_extendedLayer->m_delegate = this;

    queueInMainThread([this] {
        auto color = colorForPage(m_lastPage);
        m_bg->setColor(color);
        m_ground->updateGround01Color({
            static_cast<GLubyte>(color.r * 0.8f),
            static_cast<GLubyte>(color.g * 0.8f),
            static_cast<GLubyte>(color.b * 0.8f)
        });
        m_ground->updateGround02Color({
            static_cast<GLubyte>(color.r * 0.9f),
            static_cast<GLubyte>(color.g * 0.9f),
            static_cast<GLubyte>(color.b * 0.9f)
        });

        auto pg = typeinfo_cast<CarouselPage*>(m_scroll->getPage(m_lastPage));
        m_musicLabel->setText(pg->getLevel()->getSongName());
        m_musicLabel->setColor(pg->m_level->m_songID == 0 ? ccWHITE : ccColor3B{255, 130, 255});
        auto mBtn = m_musicLabel->getParent();
        mBtn->setContentSize(m_musicLabel->getContentSize());
        m_musicLabel->setPosition(mBtn->getContentSize() / 2);
        if (m_dlSongsSpr) m_dlSongsSpr->updateAnchoredPosition(Anchor::Bottom, {mBtn->getScaledContentWidth() / 2 + 3, 35.f});

        // overcharged main levels dots
        if (getLoadedSettingFast<"firee.overchargedlevels", "enabled", bool>(false) &&
            getLoadedSettingFast<"firee.overchargedlevels", "page-icons", bool>(false)) {
            m_scroll->unschedule(schedule_selector(BoomScrollLayer::updateDots));
            if (auto batch = m_scroll->getChildByType<CCSpriteBatchNode>(0)) {
                batch->removeMeAndCleanup();
                m_scroll->m_dots->removeAllObjects();
                auto menu = CCMenu::create();
                for (int i = 0; i < m_scroll->m_dynamicObjects->count(); i++) {
                    auto level = static_cast<GJGameLevel*>(m_scroll->m_dynamicObjects->objectAtIndex(i));
                    auto dot = Make<DiffSprite>::create()
                        .id("difficulty-sprite")
                        .scale(.35f);
                    dot->updateWithLevel(level);
                    auto dotBtn = CCMenuItemExt::createSpriteExtra(dot, [this, i](auto) {
                        m_scroll->quickUpdate();
                        m_scroll->moveToPage(i);
                        m_scroll->quickUpdate();
                    });
                    menu->addChild(dotBtn, 5);
                    m_scroll->m_dots->addObject(dotBtn);
                }
                menu->setPosition(0, 0);
                m_scroll->addChild(menu, 5);
                m_scroll->schedule(schedule_selector(BoomScrollLayer::updateDots));
            }
        }
    });
    m_locked = false;
    m_loading->removeFromParent();
    m_loading = nullptr;
}

void ListCarouselLayer::loadLevelsFailed(char const* key, int type) {
    Notification::create("Failed to load levels.", NotificationIcon::Error)->show();
    log::error("Failed to load levels. {} {}", key, type);
    m_locked = false;
    m_loading->removeFromParent();
    m_loading = nullptr;
}

void ListCarouselLayer::fetchLevels() {
    if (m_list->m_listType == GJLevelType::Editor) {
        auto levels = m_list->getListLevelsArray(nullptr);
        loadLevelsFinished(levels, nullptr, 0);
        return;
    }
    m_loading = Make<LoadingSpinner>::create(60.f)
        .zOrder(5)
        .parentAtPos(this, Anchor::Center);
    auto glm = GameLevelManager::get();
    glm->m_levelManagerDelegate = this;
    glm->getOnlineLevels(GJSearchObject::create(SearchType::LevelListsOnClick, std::to_string(m_list->m_listID)));
}

void ListCarouselLayer::likedItem(LikeItemType type, int id, bool liked) {
    if (auto il = CCScene::get()->getChildByType<InfoLayer>(); il && il->getUserFlag("modified"_spr)) {
        if (auto node = *NodeQuery(il->m_mainLayer).id("refresh-menu").id<CCMenuItemSpriteExtra>("like-button"_spr)) {
            node->setEnabled(false);
            if (auto spr = typeinfo_cast<CCSprite*>(node->getNormalImage())) {
                spr->setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("GJ_like2Btn2_001.png"));
            }
        }
    }
    LikeItemDelegate::likedItem(type, id, liked);
}

CarouselPage* ListCarouselLayer::getPageForLevel(GJGameLevel* level) {
    if (!m_scroll) return nullptr;
    for (auto page : m_scroll->m_pages->asExt<CarouselPage>()) {
        if (page->getLevel() == level) return page;
    }
    return nullptr;
}

ccColor3B ListCarouselLayer::colorForPage(int page) {
    while (page < 0) page += getPageCount();
    switch (page % 9) {
        case 0: return GameManager::get()->colorForIdx(5);
        case 1: return GameManager::get()->colorForIdx(7);
        case 2: return GameManager::get()->colorForIdx(8);
        case 3: return GameManager::get()->colorForIdx(9);
        case 4: return GameManager::get()->colorForIdx(10);
        case 5: return GameManager::get()->colorForIdx(11);
        case 6: return GameManager::get()->colorForIdx(1);
        case 7: return GameManager::get()->colorForIdx(3);
        case 8: return GameManager::get()->colorForIdx(4);
        default: return GameManager::get()->colorForIdx(5);
    }
}

ccColor3B ListCarouselLayer::getColorValue(int fromPage, int toPage, float progress) {
    float t = std::clamp(progress / 0.66667f - 0.2f, 0.f, 1.f);
    if (t <= 0.2) t = 0.f;
    else if (t >= .8f) t = 1.f;
    else t = (t - .2f) / .6f;

    auto from = colorForPage(fromPage);
    auto to = colorForPage(toPage);

    return {
        static_cast<GLubyte>(from.r * (1.0f - t) + to.r * t),
        static_cast<GLubyte>(from.g * (1.0f - t) + to.g * t),
        static_cast<GLubyte>(from.b * (1.0f - t) + to.b * t)
    };
}

ListCarouselLayer* ListCarouselLayer::create(GJLevelList* list, int page) {
    auto ret = new ListCarouselLayer;
    if (!ret->init(list, page)) {
        delete ret;
        return nullptr;
    }
    ret->autorelease();
    return ret;
}
