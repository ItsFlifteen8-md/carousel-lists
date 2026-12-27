#include <Geode/Geode.hpp>
#include <Geode/modify/LevelBrowserLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/EndLevelLayer.hpp>
#include <Geode/modify/LevelListCell.hpp>
#include <Geode/modify/CustomSongWidget.hpp>
#include "main.hpp"
#include "ui/ListCarouselLayer.hpp"
#include <emerald/Prelude.hpp>
#include <emerald/utils/Settings.hpp>
#include <emerald/ui/ThanksPopup.hpp>

using namespace geode::prelude;
using namespace emerald::prelude;

// class $modify(MyListLayer, LevelListLayer) {
// 	bool init(GJLevelList* list) {
// 		if (!LevelListLayer::init(list)) return false;
//
// 		auto myButton = CCMenuItemExt::createSpriteExtraWithFrameName("GJ_likeBtn_001.png", 1.f, [list](auto){
// 			pushSceneWithLayer(ListMainLevelLayer::create(list));
// 		});
// 	    myButton->setID("my-button"_spr);
//
// 		auto menu = this->getChildByID("right-side-menu");
// 		menu->addChild(myButton);
// 		menu->updateLayout();
// 		return true;
// 	}
// };

Helper* Helper::get() {
	static auto instance = new Helper;
	return instance;
}


class $modify(ListPauseLayer, PauseLayer) {
	void onQuit(CCObject* sender) {
		auto playLayer = PlayLayer::get();
		if (!playLayer->getUserFlag("from-lmlp"_spr)) return PauseLayer::onQuit(sender);
		auto helper = Helper::get();

		auto layer = ListCarouselLayer::create(helper->m_list, helper->m_page);
		auto scene = CCScene::create();
		scene->addChild(layer);
		CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(.5f, scene));

		playLayer->resetAudio();
		FMODAudioEngine::get()->unloadAllEffects();
		FMODAudioEngine::get()->playEffect("quitSound_01.ogg", 1.f, 0.f, 0.7f);
		GameManager::get()->fadeInMenuMusic();
		helper->m_list = nullptr;
	}
};

class $modify(ListEndLevelLayer, EndLevelLayer) {
	void onMenu(CCObject* sender) {
		auto playLayer = PlayLayer::get();
		if (!playLayer->getUserFlag("from-lmlp"_spr)) return EndLevelLayer::onMenu(sender);
		auto helper = Helper::get();

		auto layer = ListCarouselLayer::create(helper->m_list, helper->m_page);
		auto scene = CCScene::create();
		scene->addChild(layer);
		CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(.5f, scene));

		playLayer->resetAudio();
		FMODAudioEngine::get()->unloadAllEffects();
		FMODAudioEngine::get()->playEffect("quitSound_01.ogg", 1.f, 0.f, 0.7f);
		GameManager::get()->fadeInMenuMusic();
		helper->m_list = nullptr;
	}
};

class $modify(LevelListCell) {
	void onClick(CCObject* sender) {
		if (m_levelList->m_listType == GJLevelType::Editor) return LevelListCell::onClick(sender);
		auto gm = GameManager::sharedState();
		if (gm->onlyCuratedLevels()) {
			gm->showParentalRestrictedAlert();
			return;
		}
		pushSceneWithLayer(ListCarouselLayer::create(m_levelList));
	}
};

class $modify(CustomSongWidget) {
	void updateSongInfo() {
		CustomSongWidget::updateSongInfo();
		if (getUserFlag("scaled"_spr)) {
			auto pos = m_buttonMenu->convertToNodeSpace(this->convertToWorldSpace(m_artistLabel->getPosition()));
			pos.x += m_artistLabel->getScaledContentWidth() + 9.f + m_moreBtn->getContentWidth() * m_moreBtn->m_baseScale / 2;
			pos.y -= 2.f;
			m_moreBtn->setPosition(pos);
		}
	}
};

$on_mod(Loaded) {
	ButtonSettingPressedEventV3(Mod::get(), "thx").listen([] (auto buttonKey) {
		static std::vector<ThanksPopup::Credit> credits{
			PlayerCredit{
				.username = "Capeling",
				.accountId = 18226543,
				.userId = 160504868,
				.whatFor = "Some help loading into levels",
				.btns = {
					{"github.png"_gode, "https://github.com/capeling"},
				},
			},
			PlayerCredit{
				.username = "Prevter",
				.accountId = 7696536,
				.userId = 54281552,
				.whatFor = "Named the mod",
				.btns = {
					{"github.png"_gode, "https://github.com/prevter"},
				},
			},
			ModCredit{
				.name = "Level Thumbnails",
				.modId = "cdc.level_thumbnails",
				.whatFor = "Thumbnails used in Overcharged Main Levels compatibility",
				.btns = {
						{"homepage.png"_gode, "https://levelthumbs.prevter.me/"},
						{"github.png"_gode, "https://github.com/Level-Thumbnails/level-thumbs-mod"},
				}
			}
        };
        ThanksPopup::create(Style::Geode, credits)->show();
    }).leak();
}