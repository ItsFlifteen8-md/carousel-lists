#pragma once

#include <Geode/cocos/layers_scenes_transitions_nodes/CCLayer.h>
#include <Geode/loader/Mod.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/LazySprite.hpp>
#include <Geode/ui/LoadingSpinner.hpp>
#include <Geode/ui/ProgressBar.hpp>

#include "DiffSprite.hpp"
#include "ListCarouselLayer.hpp"

class CarouselPage : public cocos2d::CCLayer {
public:
    virtual bool init(ListCarouselLayer* layer);

    virtual void updateForLevel(GJGameLevel* level);
    GJGameLevel* getLevel();

    virtual void playStep1();
    void playStep2();
    void playStep3();
    void loadLevelStep();
    virtual void playStep4();

    bool shouldDownload();
    void createOMLClipper(CCNode* node);

    void onPlay();

    static CarouselPage* create(ListCarouselLayer* layer);

    GJGameLevel* m_level = nullptr;
    ListCarouselLayer* m_layer = nullptr;

    geode::LoadingSpinner* m_loadingCircle = nullptr;

    geode::ProgressBar* m_normProgress = nullptr;
    geode::Label* m_normLabel = nullptr;
    geode::ProgressBar* m_pracProgress = nullptr;
    geode::Label* m_pracLabel = nullptr;
    geode::Label* m_platTime = nullptr;
    geode::Label* m_platPoints = nullptr;

    geode::Button* m_button = nullptr;
    geode::Label* m_creatorLabel = nullptr;

    geode::Label* m_titleLabel = nullptr;
    DiffSprite* m_diffSprite = nullptr;
    CCNode* m_tagRow = nullptr;

    CCNode* m_starsContainer = nullptr;
    cocos2d::CCSprite* m_starsIcon = nullptr;
    geode::Label* m_starsLabel = nullptr;
    CCNode* m_orbsContainer = nullptr;
    geode::Label* m_orbsLabel = nullptr;

    cocos2d::CCSprite* m_downloadSprite = nullptr;
    cocos2d::CCProgressTimer* m_progressTimer = nullptr;

    CCNode* m_coinContainer = nullptr;

    geode::Ref<cocos2d::CCScene> m_playScene = nullptr;

    geode::LazySprite* m_omlLevelBG = nullptr;
    cocos2d::CCClippingNode* m_clippingNode = nullptr;

    bool m_showedSongWarning = false;
    bool m_loadPlatformerSave = false;
};
