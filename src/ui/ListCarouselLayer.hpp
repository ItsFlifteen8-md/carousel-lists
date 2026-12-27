#pragma once
#include <Geode/cocos/layers_scenes_transitions_nodes/CCLayer.h>
#include <Geode/binding/BoomScrollLayerDelegate.hpp>
#include <Geode/binding/DynamicScrollDelegate.hpp>
#include <Geode/binding/LevelDownloadDelegate.hpp>
#include <Geode/binding/LevelManagerDelegate.hpp>
#include <Geode/binding/LikeItemDelegate.hpp>
#include <Geode/binding/GJLevelList.hpp>
#include <Geode/ui/Label.hpp>
#include <Geode/utils/cocos.hpp>

class CarouselPage;

class ListCarouselLayer : public cocos2d::CCLayer, public BoomScrollLayerDelegate, public DynamicScrollDelegate, public LevelDownloadDelegate, public LevelManagerDelegate, public LikeItemDelegate {
protected:
    ~ListCarouselLayer() override;
public:
    virtual bool init(GJLevelList* list, int page);

    void onEnter() override;

    void keyDown(cocos2d::enumKeyCodes key, double) override;

    void keyBackClicked() override;

    void updatePageWithObject(CCObject* layer, CCObject* object) override;
    void scrollLayerMoved(cocos2d::CCPoint position) override;

    void levelDownloadFinished(GJGameLevel* level) override;
    void levelDownloadFailed(int response) override;

    void loadLevelsFinished(cocos2d::CCArray* levels, char const* key, int type) override;
    void loadLevelsFailed(char const* key, int type) override;

    void fetchLevels();

    void likedItem(LikeItemType type, int id, bool liked) override;

    CarouselPage* getPageForLevel(GJGameLevel* level);
    int getPageCount();
    cocos2d::ccColor3B colorForPage(int page);
    cocos2d::ccColor3B getColorValue(int current_page, int next_page, float progress);

    static ListCarouselLayer* create(GJLevelList* list, int page = 0);

    geode::Ref<GJLevelList> m_list = nullptr;
    cocos2d::CCSprite* m_bg = nullptr;
    GJGroundLayer* m_ground = nullptr;
    BoomScrollLayer* m_scroll = nullptr;
    GJGameLevel* m_downloading = nullptr;
    geode::Label* m_musicLabel = nullptr;
    cocos2d::CCSprite* m_dlSongsSpr = nullptr;
    bool m_locked = false;
    int m_lastPage = 0;
    geode::LoadingSpinner* m_loading = nullptr;
    int m_downloadLock = 0;
    bool m_firstView = true;
};
