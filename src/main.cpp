#include <Geode/Geode.hpp>
#include <Geode/modify/CreatorLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <set>
#include "levels.hpp"

using namespace geode::prelude;

static int s_savedWorldIndex = 0;

class WorldLvl : public LevelDownloadDelegate {
public:
    WorldLevel wlvl;
    void levelDownloadFinished(GJGameLevel* level) override {
        GameLevelManager::get()->m_levelDownloadDelegate = nullptr;
        if (!level) return;
        if (!wlvl.authorName.empty() && level->m_creatorName.empty()) {
            level->m_creatorName = wlvl.authorName;
        }
        auto scene = LevelInfoLayer::scene(level, false);
        scene->setUserObject("is-world-level"_spr, CCBool::create(true));
        CCDirector::get()->pushScene(CCTransitionFade::create(0.5f, scene));
    }
    void levelDownloadFailed(int id) override {
        GameLevelManager::get()->m_levelDownloadDelegate = nullptr;
        FLAlertLayer::create(
            "Download Failed",
            "Failed to download the level. Please check your internet connection.",
            "OK"
        )->show();
    }
};
static inline WorldLvl s_delegate;

class WorldsLayer : public cocos2d::CCLayer {
protected:
    int m_worldIdx = 0;

public:
    static WorldsLayer* create(int worldIdx = 0) {
        auto ret = new WorldsLayer();
        if (ret && ret->init(worldIdx)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init(int worldIdx) {
        if (!CCLayer::init()) return false;
        m_worldIdx = worldIdx;
        s_savedWorldIndex = worldIdx;
        auto win = CCDirector::get()->getWinSize();

        auto menu = CCMenu::create();
        menu->setID("world-menu");
        menu->setPosition({0, 0});
        this->addChild(menu, 1);

        // Nut Info (i)
        auto infoSpr = CCSprite::createWithSpriteFrameName("GJ_infoBtn_001.png");
        infoSpr->setScale(0.8f);
        auto infoBtn = CCMenuItemSpriteExtra::create(infoSpr, nullptr, this, menu_selector(WorldsLayer::onInfo));
        infoBtn->setID("info-btn");
        infoBtn->setPosition({ win.width - infoSpr->getContentSize().width / 2 - 10.f,
                               win.height - infoSpr->getContentSize().height / 2 - 10.f });
        menu->addChild(infoBtn);

        // Nut Back
        auto backSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        auto backBtn = CCMenuItemSpriteExtra::create(backSpr, nullptr, this, menu_selector(WorldsLayer::onBack));
        backBtn->setPosition({30.f, win.height - 30.f});
        backBtn->setID("back-btn");
        menu->addChild(backBtn);

        // Nut chuyen World BEN TRAI (y het nut chuyen Main Level)
        auto leftSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        auto leftBtn = CCMenuItemSpriteExtra::create(leftSpr, nullptr, this, menu_selector(WorldsLayer::onPrevWorld));
        leftBtn->setID("prev-world-btn");
        leftBtn->setPosition({ 25.f, win.height / 2 });
        menu->addChild(leftBtn);

        // Nut chuyen World BEN PHAI (y het nut chuyen Main Level)
        auto rightSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        rightSpr->setFlipX(true);
        auto rightBtn = CCMenuItemSpriteExtra::create(rightSpr, nullptr, this, menu_selector(WorldsLayer::onNextWorld));
        rightBtn->setID("next-world-btn");
        rightBtn->setPosition({ win.width - 25.f, win.height / 2 });
        menu->addChild(rightBtn);

        // Tieu de World
        auto title = CCLabelBMFont::create("W1", "bigFont.fnt");
        title->setID("world-name");
        title->setPosition({ win.width / 2, win.height - 25.f });
        title->setScale(0.6f);
        this->addChild(title, 2);

        // Mo ta phu ben duoi
        auto funnytext = CCLabelBMFont::create("", "bigFont.fnt");
        funnytext->setID("funny-text");
        funnytext->setPosition({ win.width / 2, 22.f });
        funnytext->setScale(0.38f);
        this->addChild(funnytext, 2);

        this->loadWorld(m_worldIdx);
        this->schedule(schedule_selector(WorldsLayer::refreshLvls), 1.0f);

        return true;
    }

    void loadWorld(int idx) {
        auto win = CCDirector::get()->getWinSize();
        auto worlds = getWorlds(win.width, win.height);
        if (worlds.empty()) return;

        if (idx < 0) idx = 0;
        if (idx >= static_cast<int>(worlds.size())) idx = static_cast<int>(worlds.size()) - 1;

        m_worldIdx = idx;
        s_savedWorldIndex = idx;
        const auto& w = worlds[m_worldIdx];

        // Cap nhat hinh nen theo so thu tu World
        if (auto oldBg = this->getChildByID("world-bg")) {
            oldBg->removeFromParentAndCleanup(true);
        }
        std::string bgName = "World" + std::to_string(m_worldIdx + 1) + ".png";
        auto bg = CCSprite::create((bgName + ""_spr).c_str());
        if (!bg) bg = CCSprite::create("World1.png"_spr);
        if (bg) {
            bg->setID("world-bg");
            bg->setAnchorPoint({0.5f, 0.5f});
            bg->setPosition({ win.width / 2, win.height / 2 });
            bg->setScaleX(win.width / bg->getContentSize().width);
            bg->setScaleY(win.height / bg->getContentSize().height);
            this->addChild(bg, -1);
        }

        // Phat nhac nen cua World
        if (!w.audio.empty()) {
            GameManager::get()->playMenuMusic();
        }

        if (auto title = static_cast<CCLabelBMFont*>(this->getChildByID("world-name"))) {
            title->setString(w.title.c_str());
        }
        if (auto sub = static_cast<CCLabelBMFont*>(this->getChildByID("funny-text"))) {
            sub->setString(w.desc.c_str());
        }

        this->refreshLvls(0);
    }

    void refreshLvls(float) {
        auto win = CCDirector::get()->getWinSize();
        auto menu = static_cast<CCMenu*>(this->getChildByID("world-menu"));
        if (!menu) return;

        // Xoa cac nut quai vat cu de ve lai trang thai moi nhat
        auto children = menu->getChildren();
        if (children && children->count() > 0) {
            for (int i = static_cast<int>(children->count()) - 1; i >= 0; --i) {
                auto btn = static_cast<CCNode*>(children->objectAtIndex(i));
                std::string id = btn->getID();
                if (id.rfind("lvl-", 0) == 0) {
                    menu->removeChild(btn, true);
                }
            }
        }

        auto worlds = getWorlds(win.width, win.height);
        if (m_worldIdx < 0 || m_worldIdx >= static_cast<int>(worlds.size())) return;
        const auto& lvls = worlds[m_worldIdx].levels;

        std::set<int> completed;
        if (auto arr = GameLevelManager::get()->getCompletedLevels(false)) {
            for (auto g : CCArrayExt<GJGameLevel*>(arr)) {
                if (g) {
                    completed.insert(g->m_levelID.value());
                }
            }
        }

        bool bossDefeated = false;

        for (size_t i = 0; i < lvls.size(); ++i) {
            const auto& e = lvls[i];
            // Quai 1 mo khoa san, cac quai sau mo khi thang quai ngay truoc no
            bool unlocked = (e.order == 1) ||
                (e.order >= 2 && static_cast<size_t>(e.order - 2) < lvls.size() &&
                 completed.count(lvls[e.order - 2].levelID) > 0);

            if (i == lvls.size() - 1 && completed.count(e.levelID) > 0) {
                bossDefeated = true;
            }

            // VAN DE 1: Hien san quai vat 2, 3, 4... o tinh trang bi khoa (khong an di)
            const char* frame = unlocked
                ? "worldLevelBtn_001.png"_spr
                : "worldLevelBtn_locked_001.png"_spr;
            auto spr = CCSprite::createWithSpriteFrameName(frame);

            // Du phong neu thieu frame bi khoa trong spritesheet
            if (!spr) {
                spr = CCSprite::createWithSpriteFrameName("worldLevelBtn_001.png"_spr);
                if (!spr) {
                    spr = CCSprite::createWithSpriteFrameName(unlocked ? "GJ_playBtn2_001.png" : "GJ_lock_001.png");
                }
                if (!unlocked && spr) {
                    spr->setColor({95, 95, 95});
                }
            }

            // Boss cuoi moi World to hon
            if (spr) {
                if (i == lvls.size() - 1) {
                    spr->setScale(1.45f);
                } else {
                    spr->setScale(0.95f);
                }
            }

            auto btn = CCMenuItemSpriteExtra::create(spr, nullptr, this, menu_selector(WorldsLayer::onWorld));
            btn->setID("lvl-" + std::to_string(e.levelID));
            btn->setTag(e.levelID);
            btn->setPosition({e.x, e.y});
            btn->setEnabled(unlocked); // Khoa bam neu chua thang quai truoc
            menu->addChild(btn);
        }

        // Hien nut trai de quay lai World cu (khi dang o World 2 tro len)
        if (auto leftBtn = menu->getChildByID("prev-world-btn")) {
            leftBtn->setVisible(m_worldIdx > 0);
        }
        // Chi hien nut phai o giua ben phai khi DA DANH THANG BOSS World hien tai
        if (auto rightBtn = menu->getChildByID("next-world-btn")) {
            rightBtn->setVisible(bossDefeated && m_worldIdx < static_cast<int>(worlds.size()) - 1);
        }
    }

    void onPrevWorld(CCObject*) {
        if (m_worldIdx > 0) {
            this->loadWorld(m_worldIdx - 1);
        }
    }

    void onNextWorld(CCObject*) {
        auto win = CCDirector::get()->getWinSize();
        auto worlds = getWorlds(win.width, win.height);
        if (m_worldIdx < static_cast<int>(worlds.size()) - 1) {
            this->loadWorld(m_worldIdx + 1);
        }
    }

    void onInfo(CCObject*) {
        auto win = CCDirector::get()->getWinSize();
        if (this->getChildByID("help-me")) {
            this->onClosePromo(nullptr);
            return;
        }
        auto promo = CCSprite::create("promo.png"_spr);
        if (!promo) return;

        float scaleX = (win.width * 0.8f) / promo->getContentSize().width;
        float scaleY = (win.height * 0.8f) / promo->getContentSize().height;
        float scale = std::min(scaleX, scaleY);
        promo->setID("help-me");
        promo->setScale(scale);
        promo->setPosition({ win.width / 2, win.height / 2 });
        this->addChild(promo, 1000);

        float promoW = promo->getContentSize().width * scale;
        float promoH = promo->getContentSize().height * scale;

        auto xSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
        auto closeBtn = CCMenuItemSpriteExtra::create(xSpr, nullptr, this, menu_selector(WorldsLayer::onClosePromo));
        closeBtn->setPosition({
            promo->getPositionX() - promoW / 2 + xSpr->getContentSize().width * 0.5f - 24.f,
            promo->getPositionY() + promoH / 2 - xSpr->getContentSize().height * 0.5f + 24.f
        });
        closeBtn->setID("promo-close");

        auto promoMenu = CCMenu::create();
        promoMenu->setID("promo-menu");
        promoMenu->setPosition({0, 0});
        promoMenu->addChild(closeBtn);
        this->addChild(promoMenu, 1001);
    }

    void onClosePromo(CCObject*) {
        if (auto promo = this->getChildByID("help-me"))
            promo->removeFromParentAndCleanup(true);
        if (auto promoMenu = this->getChildByID("promo-menu"))
            promoMenu->removeFromParentAndCleanup(true);
    }

    void onBack(CCObject*) {
        GameManager::get()->fadeInMenuMusic();
        CCDirector::get()->replaceScene(
            CCTransitionFade::create(0.5f, CreatorLayer::scene())
        );
    }

    void onWorld(CCObject* sender) {
        int id = static_cast<CCMenuItemSpriteExtra*>(sender)->getTag();
        auto win = CCDirector::get()->getWinSize();
        auto worlds = getWorlds(win.width, win.height);
        if (m_worldIdx >= 0 && m_worldIdx < static_cast<int>(worlds.size())) {
            for (const auto& e : worlds[m_worldIdx].levels) {
                if (e.levelID == id) {
                    s_delegate.wlvl = e;
                    break;
                }
            }
        }
        auto glm = GameLevelManager::get();
        if (auto existing = glm->getSavedLevel(id)) {
            s_delegate.levelDownloadFinished(existing);
            return;
        }
        glm->m_levelDownloadDelegate = &s_delegate;
        glm->downloadLevel(id, false, 0);
    }

    static CCScene* scene(int worldIdx = 0) {
        auto scene = CCScene::create();
        scene->addChild(WorldsLayer::create(worldIdx));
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

        if (!mapBtn) {
            for (auto child : CCArrayExt<CCNode*>(this->getChildren())) {
                if (auto menu = typeinfo_cast<CCMenu*>(child)) {
                    for (auto item : CCArrayExt<CCNode*>(menu->getChildren())) {
                        if (auto btn = typeinfo_cast<CCMenuItemSpriteExtra*>(item)) {
                            if (btn->getID().find("map") != std::string::npos) {
                                mapBtn = btn;
                                break;
                            }
                        }
                    }
                }
                if (mapBtn) break;
            }
        }

        if (mapBtn) {
            mapBtn->setTarget(this, menu_selector(MyCreatorLayer::onWorldsBtn));
            auto spr = CCSprite::create("worlds.png"_spr);
            if (!spr) spr = CCSprite::create("worldsBtn.png"_spr);
            if (spr) {
                float oldW = mapBtn->getContentSize().width;
                float oldH = mapBtn->getContentSize().height;
                spr->setScale(oldW / spr->getContentSize().width);
                spr->setPosition({ oldW / 2.f, oldH / 2.f });
                mapBtn->removeAllChildren();
                mapBtn->addChild(spr);
            }
        }
    }

    void onWorldsBtn(CCObject*) {
        CCDirector::get()->replaceScene(CCTransitionFade::create(0.5f, WorldsLayer::scene(s_savedWorldIndex)));
    }
};
