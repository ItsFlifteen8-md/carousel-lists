#pragma once
#include <Geode/ui/Popup.hpp>

class SongWidgetPopup : public geode::Popup {
public:
    bool init(GJGameLevel* level);

    void show() override;
    void onClose(CCObject*) override;
    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;

    static SongWidgetPopup* create(GJGameLevel* level);

    CustomSongWidget* m_widget = nullptr;
    bool m_closing = false;
};
