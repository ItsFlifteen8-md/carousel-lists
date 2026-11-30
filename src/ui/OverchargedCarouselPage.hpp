#pragma once

#include <Geode/ui/NineSlice.hpp>

#include "CarouselPage.hpp"

class OverchargedCarouselPage : public CarouselPage {
public:
    bool init(ListCarouselLayer* layer) override;
    void updateForLevel(GJGameLevel* m_level) override;
    void playStep1() override;
    void playStep3() override;

    static OverchargedCarouselPage* create(ListCarouselLayer* layer);

    bool m_isPractice = false;
    geode::NineSlice* m_levelDisplay;
    geode::Button* m_practiceBtn;
    CustomSongWidget* m_csw;
    CustomSongWidget* m_mlcsw;

    CCNode* m_likesContainer;
    geode::Label* m_likesLabel;
    CCNode* m_downloadsContainer;
    geode::Label* m_downloadsLabel;
    CCNode* m_lengthContainer;
    geode::Label* m_lengthLabel;
};
