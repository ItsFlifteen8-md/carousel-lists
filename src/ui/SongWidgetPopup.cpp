#include "SongWidgetPopup.hpp"

using namespace geode::prelude;

bool SongWidgetPopup::init(GJGameLevel* level) {
    if (!Popup::init(300, 90)) return false;
    auto song = level->m_songID == 0 ? LevelTools::getSongObject(level->m_audioTrack) : SongInfoObject::create(level->m_songID);
    m_widget = CustomSongWidget::create(song, nullptr, false, false, true, level->m_songID == 0, false, false, 0, false, true);
    m_widget->updateWithMultiAssets(level->m_songIDs, level->m_sfxIDs, 0);
    m_widget->updateSongInfo();

    addChild(m_widget);
    setOpacity(0);
    setUserFlag("undefined0.draggable-popups/undraggable-popup", true);
    m_buttonMenu->retain();
    m_buttonMenu->removeFromParentAndCleanup(false);
    m_buttonMenu->setAnchorPoint({0, 1});
    m_buttonMenu->setPosition({25, getContentHeight() + 40});
    addChild(m_buttonMenu);
    m_buttonMenu->release();
    return true;
}

SongWidgetPopup* SongWidgetPopup::create(GJGameLevel* level) {
    auto ret = new SongWidgetPopup;
    if (!ret->init(level)) {
        delete ret;
        return nullptr;
    }
    ret->autorelease();
    return ret;
}

void SongWidgetPopup::show() {
    if (m_noElasticity) return Popup::show();
    m_noElasticity = true;
    Popup::show();
    m_mainLayer->setVisible(false);
    m_noElasticity = false;
    m_widget->setPosition({getContentWidth() / 2, -m_widget->getChildByType<CCScale9Sprite>()->getContentHeight() / 2});
    m_widget->stopAllActions();
    m_widget->runAction(CCEaseSineOut::create(CCMoveTo::create(0.15, {getContentWidth() / 2, m_widget->getChildByType<CCScale9Sprite>()->getContentHeight() / 2})));
    runAction(CCFadeTo::create(0.15, 105));
    m_buttonMenu->runAction(CCEaseSineOut::create(CCMoveTo::create(0.15, {25, getContentHeight() - 20})));
}

void SongWidgetPopup::onClose(CCObject*) {
    if (m_closing) return;
    setKeyboardEnabled(false);
    setKeypadEnabled(false);
    setTouchEnabled(false);
    setMouseEnabled(false);

    m_widget->stopAllActions();
    m_widget->runAction(CCSequence::createWithTwoActions(
        CCMoveTo::create(0.075, {getContentWidth() / 2, -m_widget->getChildByType<CCScale9Sprite>()->getContentHeight() / 2}),
        CallFuncExt::create([this]{
            removeFromParent();
        })
    ));
    runAction(CCFadeTo::create(0.075, 0));

    m_buttonMenu->runAction(CCSequence::createWithTwoActions(
        CCMoveTo::create(0.075, {25, getContentHeight() + 40}),
        CallFuncExt::create([this]{
            removeFromParent();
        })
    ));

    m_closing = true;
}
