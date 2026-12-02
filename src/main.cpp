#include <Geode/Geode.hpp>
#include <Geode/modify/CreatorLayer.hpp>
#include <set>
#include <cmath>
#include "levels.hpp"

using namespace geode::prelude;

// Sửa Lỗi 3: Tải màn mới qua getOnlineLevels dự phòng nếu downloadLevel trực tiếp bị server chặn
class WorldLvl : public LevelDownloadDelegate, public LevelManagerDelegate {
public:
    WorldLevel wlvl;
    int pendingID = 0;

    void levelDownloadFinished(GJGameLevel* level) override {
        auto glm = GameLevelManager::get();
        glm->m_levelDownloadDelegate = nullptr;
        glm->m_levelManagerDelegate = nullptr;
        if (!level) return;

        if (!wlvl.authorName.empty() && level->m_creatorName.empty()) {
            level->m_creatorName = wlvl.authorName;
        }
        auto scene = LevelInfoLayer::scene(level, false);
        scene->setUserObject("is-world-level"_spr, CCBool::create(true));
        CCDirector::get()->pushScene(CCTransitionFade::create(0.5f, scene));
    }

    void levelDownloadFailed(int id) override {
        auto glm = GameLevelManager::get();
        glm->m_levelDownloadDelegate = nullptr;
        // Thử tải qua bộ tìm kiếm Search nếu server từ chối tải trực tiếp
        if (pendingID > 0) {
            int searchID = pendingID;
            pendingID = 0;
            glm->m_levelManagerDelegate = this;
            auto searchObj = GJSearchObject::create(SearchType::Search, std::to_string(searchID));
            glm->getOnlineLevels(searchObj);
            return;
        }
        FLAlertLayer::create(
            "Download Failed",
            "Failed to download the level. Please check your connection.",
            "OK"
        )->show();
    }

    void loadLevelsFinished(CCArray* levels, char const* key, int type) override {
        auto glm = GameLevelManager::get();
        glm->m_levelManagerDelegate = nullptr;
        if (levels && levels->count() > 0) {
            if (auto lvl = static_cast<GJGameLevel*>(levels->objectAtIndex(0))) {
                glm->m_levelDownloadDelegate = this;
                glm->downloadLevel(lvl->m_levelID.value(), false, 0);
                return;
            }
        }
        FLAlertLayer::create("Download Failed", "Level not found on server.", "OK")->show();
    }

    void loadLevelsFailed(char const* key, int type) override {
        GameLevelManager::get()->m_levelManagerDelegate = nullptr;
        FLAlertLayer::create("Download Failed", "Server did not respond.", "OK")->show();
    }
};
static inline WorldLvl s_delegate;

class WorldsLayer : public cocos2d::CCLayer {
protected:
    int m_currentWorld = 1;
    int m_totalWorlds = 8;

public:
    static WorldsLayer* create(int world = 1) {
        auto ret = new WorldsLayer();
        if (ret && ret->init(world)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init(int world) {
        if (!CCLayer::init()) return false;
        m_currentWorld = world;
        auto win = CCDirector::get()->getWinSize();
        m_totalWorlds = static_cast<int>(getWorlds(win.width, win.height).size());
        if (m_totalWorlds < 1) m_totalWorlds = 8;

        auto menu = CCMenu::create();
        menu->setID("world-menu");
        menu->setPosition({0, 0});
        this->addChild(menu, 2);

        auto infoSpr = CCSprite::createWithSpriteFrameName("GJ_infoBtn_001.png");
        infoSpr->setScale(0.8f);
        auto infoBtn = CCMenuItemSpriteExtra::create(
            infoSpr, nullptr, this, menu_selector(WorldsLayer::onInfo)
        );
        infoBtn->setID("info-btn");
        infoBtn->setPosition({
            win.width - infoSpr->getContentSize().width / 2 - 10.f,
            win.height - infoSpr->getContentSize().height / 2 - 10.f
        });
        menu->addChild(infoBtn);

        auto backSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        auto backBtn = CCMenuItemSpriteExtra::create(
            backSpr, nullptr, this, menu_selector(WorldsLayer::onBack)
        );
        backBtn->setPosition({30.f, win.height - 30.f});
        backBtn->setID("back-btn");
        menu->addChild(backBtn);

        auto leftSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        if (!leftSpr) leftSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        auto leftBtn = CCMenuItemSpriteExtra::create(
            leftSpr, nullptr, this, menu_selector(WorldsLayer::onPrevWorld)
        );
        leftBtn->setID("prev-world-btn");
        leftBtn->setPosition({ 25.f, win.height / 2 });
        menu->addChild(leftBtn);

        auto rightSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        if (!rightSpr) rightSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        if (rightSpr) rightSpr->setFlipX(true);
        auto rightBtn = CCMenuItemSpriteExtra::create(
            rightSpr, nullptr, this, menu_selector(WorldsLayer::onNextWorld)
        );
        rightBtn->setID("next-world-btn");
        rightBtn->setPosition({ win.width - 25.f, win.height / 2 });
        menu->addChild(rightBtn);

        auto title = CCLabelBMFont::create("W1", "bigFont.fnt");
        title->setID("world-name");
        title->setPosition({ win.width / 2, win.height - 25.f });
        title->setScale(0.6f);
        this->addChild(title, 3);

        auto funnytext = CCLabelBMFont::create("", "bigFont.fnt");
        funnytext->setID("funny-text");
        funnytext->setPosition({ win.width / 2, win.height / 10 });
        funnytext->setScale(0.4f);
        this->addChild(funnytext, 3);

        this->loadWorld(m_currentWorld);
        this->schedule(schedule_selector(WorldsLayer::refreshLvls), 1.0f);
        return true;
    }
    void loadWorld(int world) {
        m_currentWorld = world;
        auto win = CCDirector::get()->getWinSize();
        auto worlds = getWorlds(win.width, win.height);

        std::string titleStr = fmt::format("World {}", world);
        std::string descStr = "";
        std::string audioStr = "TinyGroove.mp3"_spr;

        if (world >= 1 && world <= static_cast<int>(worlds.size())) {
            titleStr = worlds[world - 1].title;
            descStr = worlds[world - 1].desc;
            audioStr = worlds[world - 1].audio;
        }

        if (!audioStr.empty()) {
            FMODAudioEngine::sharedEngine()->playMusic(audioStr, true, 0.5f, 0);
        }

        if (auto oldBg = this->getChildByID("world-bg")) {
            oldBg->removeFromParentAndCleanup(true);
        }
        std::string bgPath = Mod::get()->expandSpriteName(fmt::format("World{}.png", world));
        auto bg = CCSprite::create(bgPath.c_str());
        if (!bg) {
            bg = CCSprite::create("World1.png"_spr);
        }
        if (bg) {
            bg->setID("world-bg");
            bg->setAnchorPoint({0.5f, 0.5f});
            bg->setPosition({ win.width / 2, win.height / 2 });
            bg->setScaleX(win.width / bg->getContentSize().width);
            bg->setScaleY(win.height / bg->getContentSize().height);
            this->addChild(bg, -1);
        }

        if (auto t = static_cast<CCLabelBMFont*>(this->getChildByID("world-name"))) {
            t->setString(titleStr.c_str());
        }
        if (auto s = static_cast<CCLabelBMFont*>(this->getChildByID("funny-text"))) {
            s->setString(descStr.c_str());
        }
        this->refreshLvls(0);
    }

    // Sửa Lỗi 2: Phóng to hạt worldDot_001.png lên 2.5x (scale = 2.0f) cho rõ nét
    void drawGauntletDots(CCPoint start, CCPoint end, bool unlocked) {
        float dx = end.x - start.x;
        float dy = end.y - start.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        int dotCount = static_cast<int>(dist / 24.f);
        if (dotCount < 2) return;

        for (int j = 1; j < dotCount; ++j) {
            float t = static_cast<float>(j) / static_cast<float>(dotCount);
            CCPoint pos = { start.x + dx * t, start.y + dy * t };

            auto dot = CCSprite::createWithSpriteFrameName("worldDot_001.png"_spr);
            if (!dot) {
                dot = CCSprite::create("worldDot_001.png"_spr);
            }
            if (!dot) continue;

            dot->setID("gauntlet-dot");
            dot->setPosition(pos);
            dot->setScale(2.0f); // Thu to lên ~2.6x so với mức 0.75f cũ

            if (unlocked) {
                dot->setColor({255, 255, 255});
                dot->setOpacity(255);
            } else {
                dot->setColor({110, 110, 110});
                dot->setOpacity(140);
            }

            this->addChild(dot, 1);
        }
    }

    void refreshLvls(float) {
        auto win = CCDirector::get()->getWinSize();
        auto menu = static_cast<CCMenu*>(this->getChildByID("world-menu"));
        if (!menu) return;

        auto layerChildren = this->getChildren();
        if (layerChildren && layerChildren->count() > 0) {
            for (int i = static_cast<int>(layerChildren->count()) - 1; i >= 0; --i) {
                auto node = static_cast<CCNode*>(layerChildren->objectAtIndex(i));
                if (std::string_view(node->getID()) == "gauntlet-dot") {
                    this->removeChild(node, true);
                }
            }
        }

        auto children = menu->getChildren();
        if (children && children->count() > 0) {
            for (int i = static_cast<int>(children->count()) - 1; i >= 0; --i) {
                auto btn = static_cast<CCNode*>(children->objectAtIndex(i));
                if (std::string_view(btn->getID()).rfind("lvl-", 0) == 0) {
                    menu->removeChild(btn, true);
                }
            }
        }

        auto lvls = getWorldLevels(win.width, win.height, m_currentWorld);
        std::set<int> completed;
        if (auto arr = GameLevelManager::get()->getCompletedLevels(false)) {
            for (auto g : CCArrayExt<GJGameLevel*>(arr)) {
                if (g) completed.insert(g->m_levelID.value());
            }
        }

        bool bossDefeated = false;
        for (size_t i = 0; i < lvls.size(); ++i) {
            const auto& e = lvls[i];
            bool unlocked = (e.order == 1) ||
                (e.order >= 2 && static_cast<size_t>(e.order - 2) < lvls.size() &&
                 completed.count(lvls[e.order - 2].levelID) > 0);

            if (i > 0) {
                drawGauntletDots({lvls[i - 1].x, lvls[i - 1].y}, {e.x, e.y}, unlocked);
            }

            if (i == lvls.size() - 1 && completed.count(e.levelID) > 0) {
                bossDefeated = true;
            }

            const char* frame = unlocked
                ? "worldLevelBtn_001.png"_spr
                : "worldLevelBtn_locked_001.png"_spr;
            auto spr = CCSprite::createWithSpriteFrameName(frame);
            if (!spr) {
                spr = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");
                if (!unlocked && spr) spr->setColor({110, 110, 110});
            }
            if (i == lvls.size() - 1 && spr) spr->setScale(1.4f);

            auto btn = CCMenuItemSpriteExtra::create(
                spr, nullptr, this, menu_selector(WorldsLayer::onWorld)
            );
            btn->setID("lvl-" + std::to_string(e.levelID));
            btn->setTag(e.levelID);
            btn->setPosition({e.x, e.y});
            btn->setEnabled(unlocked);
            menu->addChild(btn);
        }

        if (auto l = menu->getChildByID("prev-world-btn")) {
            l->setVisible(m_currentWorld > 1);
        }
        if (auto r = menu->getChildByID("next-world-btn")) {
            r->setVisible(bossDefeated && m_currentWorld < m_totalWorlds);
        }
    }

    void onPrevWorld(CCObject*) {
        if (m_currentWorld > 1) this->loadWorld(m_currentWorld - 1);
    }

    void onNextWorld(CCObject*) {
        if (m_currentWorld < m_totalWorlds) this->loadWorld(m_currentWorld + 1);
    }

    void onInfo(CCObject*) {
        auto win = CCDirector::get()->getWinSize();
        if (this->getChildByID("help-me")) { this->onClosePromo(nullptr); return; }
        auto promo = CCSprite::create("promo.png"_spr);
        if (!promo) return;

        float scale = std::min(
            (win.width * 0.8f) / promo->getContentSize().width,
            (win.height * 0.8f) / promo->getContentSize().height
        );
        promo->setID("help-me");
        promo->setScale(scale);
        promo->setPosition({ win.width / 2, win.height / 2 });
        this->addChild(promo, 1000);

        auto xSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
        auto closeBtn = CCMenuItemSpriteExtra::create(
            xSpr, nullptr, this, menu_selector(WorldsLayer::onClosePromo)
        );
        closeBtn->setPosition({
            promo->getPositionX() - (promo->getContentSize().width * scale) / 2 + 10.f,
            promo->getPositionY() + (promo->getContentSize().height * scale) / 2 - 10.f
        });
        closeBtn->setID("promo-close");

        auto promoMenu = CCMenu::create();
        promoMenu->setID("promo-menu");
        promoMenu->setPosition({0, 0});
        promoMenu->addChild(closeBtn);
        this->addChild(promoMenu, 1001);
    }

    void onClosePromo(CCObject*) {
        if (auto p = this->getChildByID("help-me")) p->removeFromParentAndCleanup(true);
        if (auto m = this->getChildByID("promo-menu")) m->removeFromParentAndCleanup(true);
    }

    void onBack(CCObject*) {
        GameManager::get()->fadeInMenuMusic();
        CCDirector::get()->replaceScene(CCTransitionFade::create(0.5f, CreatorLayer::scene()));
    }

    void onWorld(CCObject* sender) {
        int id = static_cast<CCMenuItemSpriteExtra*>(sender)->getTag();
        auto win = CCDirector::get()->getWinSize();
        for (const auto& e : getWorldLevels(win.width, win.height, m_currentWorld)) {
            if (e.levelID == id) { s_delegate.wlvl = e; break; }
        }
        auto glm = GameLevelManager::get();
        if (auto existing = glm->getSavedLevel(id)) {
            s_delegate.levelDownloadFinished(existing);
            return;
        }
        s_delegate.pendingID = id;
        glm->m_levelDownloadDelegate = &s_delegate;
        glm->downloadLevel(id, false, 0);
    }

    static CCScene* scene(int world = 1) {
        auto scene = CCScene::create();
        scene->addChild(WorldsLayer::create(world));
        return scene;
    }
};

class $modify(MyCreatorLayer, CreatorLayer) {
    bool init() {
        if (!CreatorLayer::init()) return false;
        this->scheduleOnce(schedule_selector(MyCreatorLayer::replaceMapButton), 0.f);
        return true;
    }

    void replaceMapButton(float) {
        CCMenuItemSpriteExtra* mapBtn = nullptr;
        if (auto menu = this->getChildByID("creator-buttons-menu")) {
            mapBtn = static_cast<CCMenuItemSpriteExtra*>(menu->getChildByID("the-map-button"));
            if (!mapBtn) mapBtn = static_cast<CCMenuItemSpriteExtra*>(menu->getChildByID("map-button"));
        }
        if (mapBtn) {
            mapBtn->setTarget(this, menu_selector(MyCreatorLayer::onWorldsBtn));
            auto spr = CCSprite::create("worlds.png"_spr);
            if (spr) {
                float oldW = mapBtn->getContentSize().width;
                spr->setScale(oldW / spr->getContentSize().width);
                spr->setPosition({ oldW / 2.f, mapBtn->getContentSize().height / 2.f });
                mapBtn->removeAllChildren();
                mapBtn->addChild(spr);
            }
        }
    }

    void onWorldsBtn(CCObject*) {
        CCDirector::get()->replaceScene(CCTransitionFade::create(0.5f, WorldsLayer::scene(1)));
    }
};
