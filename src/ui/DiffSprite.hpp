#pragma once
#include <Geode/cocos/particle_nodes/CCParticleSystemQuad.h>
#include <Geode/cocos/sprite_nodes/CCSprite.h>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/GJDifficultySprite.hpp>

// thanks xwin
#undef small

class DiffSprite : public GJDifficultySprite {
public:
    bool init(bool withLabel);

    void updateWithLevel(GJGameLevel* level);

    static DiffSprite* create(bool withLabel = false);
protected:
    std::optional<int> checkRequestedRatings(GJGameLevel* level);
    cocos2d::CCSpriteFrame* checkMoreDifficulties(GJGameLevel* level, bool small);
    cocos2d::CCSpriteFrame* checkGodlikeFaces(int diff);

    bool m_withLabel = false;
};
