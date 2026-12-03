#include "DiffSprite.hpp"

#include <Geode/Geode.hpp>
#include <emerald/Prelude.hpp>
#include <emerald/make/Make.hpp>

#include "../main.hpp"

using namespace geode::prelude;
using namespace emerald::prelude;

#define getMDBool(setting) getLoadedSettingFast<"uproxide.more_difficulties", setting, bool>(false)

bool DiffSprite::init(bool withLabel) {
    if (!GJDifficultySprite::init(0, withLabel ? GJDifficultyName::Long : GJDifficultyName::Short)) return false;
    setCascadeColorEnabled(true);
    m_withLabel = withLabel;
    setLayout(AnchorLayout::create());
    return true;
}

void DiffSprite::updateWithLevel(GJGameLevel* level) {
    // all this just to make sure other mods know whats happening
    int diff;
    if (level->m_demon) {
        diff = level->demonIconForDifficulty(static_cast<DemonDifficultyType>(level->m_demonDifficulty));
    } else if (level->m_autoLevel) {
        diff = -1;
    } else {
        diff = level->getAverageDifficulty();
    }

    if (auto rr = checkRequestedRatings(level)) {
        diff = *rr;
    }

    updateDifficultyFrame(diff, GJDifficultyName::Long);
    updateFeatureStateFromLevel(level);

    const char* frame = nullptr;

    if (level->m_isEpic >= 3) {
        frame = "GJ_epicCoin3_001.png";
    } else if (level->m_isEpic == 2) {
        frame = "GJ_epicCoin2_001.png";
    } else if (level->m_isEpic == 1) {
        frame = "GJ_epicCoin_001.png";
    } else if (level->m_featured >= 1) {
        frame = "GJ_featuredCoin_001.png";
    }

    if (frame) {
        if (auto child = Make(getChildBySpriteFrameName(this, frame))) {
            child.id("featured-sprite")
                .posAnchored(Anchor::Center, {0.f, m_withLabel ? 0.f : -5.5f});
        }
    }

    if (auto anim = Make(getChildByID("uproxide.animated_fire/animated-fire-sprite"))) {
        if (m_withLabel) anim.posAnchored(Anchor::Center, {0.f, m_featureState == GJFeatureState::Epic ? 16.875f : 15.875f});
        else anim.posAnchored(Anchor::Center, {0.f, m_featureState == GJFeatureState::Epic ? 11.375f : 10.375f});
    }

    CCSpriteFrame* override = nullptr;
    if (!override && getLoadedMod<"uproxide.more_difficulties">()) {
        override = checkMoreDifficulties(level, !m_withLabel);
    }
    // TODO: Compat without label
    if (!override && m_withLabel && getLoadedMod<"adyagd.godlikefaces">()) {
        override = checkGodlikeFaces(static_cast<int>(level->m_difficulty));
    }

    if (override) {
        setDisplayFrame(override);
    } else {
        if (level->m_autoLevel || diff == -1) {
            if (m_withLabel) setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("difficulty_auto_btn_001.png"));
            else setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName("diffIcon_auto_btn_001.png"));
        } else {
            if (m_withLabel) setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName(fmt::format("difficulty_{:02}_btn_001.png", diff).c_str()));
            else setDisplayFrame(CCSpriteFrameCache::get()->spriteFrameByName(fmt::format("diffIcon_{:02}_btn_001.png", diff).c_str()));
        }
    }
    updateLayout();
}

DiffSprite* DiffSprite::create(bool withLabel) {
    auto ret = new DiffSprite;
    if (!ret->init(withLabel)) {
        delete ret;
        return nullptr;
    }
    ret->autorelease();
    return ret;
}

std::optional<int> DiffSprite::checkRequestedRatings(GJGameLevel* level) {
    auto rr = getLoadedMod<"hiimjustin000.requested_ratings">();
    if (!rr) return std::nullopt;
    auto starsRequested = level->m_starsRequested;
    if (level->m_stars.value() == 0 && level->m_demon.value() == 0 && level->m_featured == 0 && level->m_isEpic == 0 && starsRequested > 0) {
        constexpr std::array difficulties = {
            std::make_pair(0, "na-override"),
            std::make_pair(-1, "enable-auto"),
            std::make_pair(1, "enable-easy"),
            std::make_pair(2, "enable-normal"),
            std::make_pair(3, "enable-hard"),
            std::make_pair(3, "enable-hard"),
            std::make_pair(4, "enable-harder"),
            std::make_pair(4, "enable-harder"),
            std::make_pair(5, "enable-insane"),
            std::make_pair(5, "enable-insane"),
            std::make_pair(6, "enable-demon")
        };

        auto [difficulty, key] = difficulties[starsRequested < difficulties.size() ? starsRequested : 0];
        if (rr->getSettingValue<bool>(key)) {
            return difficulty;
        }
    }
    return std::nullopt;
}

CCSpriteFrame* DiffSprite::checkMoreDifficulties(GJGameLevel* level, bool small) {
    auto md = getLoadedMod<"uproxide.more_difficulties">();
    if (!md) return nullptr;
    if (level->m_levelID == 79669868) {
        return CCSpriteFrameCache::get()->spriteFrameByName("uproxide.more_difficulties/MD_DifficultyCP.png");
    } else if (level->m_levelID == 137147681) {
        return CCSpriteFrameCache::get()->spriteFrameByName("uproxide.more_difficulties/MD_DifficultyYO.png");
    }
    int stars = level->m_stars != 0 ? level->m_stars : level->m_starsRequested;
    int epic = level->m_isEpic;
    if (stars != 4 && stars != 7 && stars != 9) return nullptr;

    if ((stars == 4 && !md->getSavedValue("casual", true)) ||
        (stars == 7 && !md->getSavedValue("tough", true)) ||
        (stars == 9 && !md->getSavedValue("cruel", true))) {
        return nullptr;
    }

    std::string extraStuff = "";

    if (small) extraStuff = "Small";

    if (getMDBool("legacy-difficulties") && !getMDBool("godlike-faces")) {
        extraStuff = fmt::format("{}_Legacy", extraStuff);
    }

    // missing texture otherise
    if (!small) {
        if (!getMDBool("legacy-difficulties") && getMDBool("godlike-faces")) {
            if (epic == 2) {
                std::string extraStuffPre = extraStuff;
                extraStuff = fmt::format("{}_Legendary", extraStuffPre);
            } else if (epic == 3) {
                std::string extraStuffPre = extraStuff;
                extraStuff = fmt::format("{}_Mythic", extraStuffPre);
            }
        }
    }

    return CCSpriteFrameCache::get()->spriteFrameByName(fmt::format("uproxide.more_difficulties/MD_Difficulty0{}{}.png", stars, extraStuff).c_str());
}

CCSpriteFrame* DiffSprite::checkGodlikeFaces(int diff) {
    return CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(
        m_featureState == GJFeatureState::Legendary || m_featureState == GJFeatureState::Mythic ?
            fmt::format("adyagd.godlikefaces/difficulty_{}_{}_{}_god.png", diff, (int)GJDifficultyName::Short, (int)m_featureState).c_str() :
            getDifficultyFrame(diff, GJDifficultyName::Short).c_str()
    );
}
