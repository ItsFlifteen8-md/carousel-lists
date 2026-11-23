#pragma once

#include <Geode/cocos/layers_scenes_transitions_nodes/CCLayer.h>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/LoadingSpinner.hpp>
#include <Geode/ui/ProgressBar.hpp>

#include "ListMainLevelLayer.hpp"

class ListMainLevelPage : public cocos2d::CCLayer {
public:
    bool init(ListMainLevelLayer* layer);

    void updateForLevel(GJGameLevel* m_level);
    void updateDiffSprite(GJGameLevel* level);
    GJGameLevel* getLevel();

    void playStep1();
    void playStep2();
    void playStep3();
    void loadLevelStep();
    void playStep4();

    bool shouldDownload();

    void onPlay();

    static ListMainLevelPage* create(ListMainLevelLayer* layer);

    GJGameLevel* m_level = nullptr;
    ListMainLevelLayer* m_layer = nullptr;

    geode::LoadingSpinner* m_loadingCircle = nullptr;

    geode::ProgressBar* m_normProgress = nullptr;
    geode::Label* m_normLabel = nullptr;
    geode::ProgressBar* m_pracProgress = nullptr;
    geode::Label* m_pracLabel = nullptr;
    geode::Label* m_platTime = nullptr;
    geode::Label* m_platPoints = nullptr;

    geode::Button* m_button = nullptr;
    geode::Label* m_creatorLabel = nullptr;

    CCNode* m_titleRow = nullptr;
    geode::Label* m_titleLabel = nullptr;
    cocos2d::CCSprite* m_diffSprite = nullptr;

    CCNode* m_starsContainer = nullptr;
    cocos2d::CCSprite* m_starsIcon = nullptr;
    geode::Label* m_starsLabel = nullptr;
    CCNode* m_orbsContainer = nullptr;
    geode::Label* m_orbsLabel = nullptr;

    cocos2d::CCSprite* m_downloadSprite = nullptr;
    cocos2d::CCProgressTimer* m_progressTimer = nullptr;

    CCNode* m_coinContainer = nullptr;

    geode::Ref<cocos2d::CCScene> m_playScene = nullptr;
};
