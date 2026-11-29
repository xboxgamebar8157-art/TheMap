#include <Geode/Geode.hpp>
#include <Geode/modify/CreatorLayer.hpp>
#include <set>
#include <string_view>
#include "levels.hpp"

using namespace geode::prelude;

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
    int m_currentWorld = 1;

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

        auto menu = CCMenu::create();
        menu->setID("world-menu");
        menu->setPosition({0, 0});
        this->addChild(menu, 1);

        // Nut Info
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

        // Nut chuyen World BEN TRAI (giong nut chuyen Main Level)
        auto leftSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        auto leftBtn = CCMenuItemSpriteExtra::create(leftSpr, nullptr, this, menu_selector(WorldsLayer::onPrevWorld));
        leftBtn->setID("prev-world-btn");
        leftBtn->setPosition({ 25.f, win.height / 2 });
        menu->addChild(leftBtn);

        // Nut chuyen World BEN PHAI (lat ngang mui ten cho giong Main Level)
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

        this->loadWorld(m_currentWorld);
        this->schedule(schedule_selector(WorldsLayer::refreshLvls), 1.0f);

        return true;
    }

    void loadWorld(int world) {
        m_currentWorld = world;
        auto win = CCDirector::get()->getWinSize();
        auto worlds = getWorlds(win.width, win.height);
        
        World currentInfo = worlds[0];
        if (world >= 1 && static_cast<size_t>(world) <= worlds.size()) {
            currentInfo = worlds[world - 1];
        }

        // Phat nhac nen cua World neu co
        if (!currentInfo.audio.empty()) {
            FMODAudioEngine::sharedEngine()->playMusic(currentInfo.audio, true, 0.5f, 0);
        }

        // Cap nhat hinh nen
        if (auto oldBg = this->getChildByID("world-bg")) {
            oldBg->removeFromParentAndCleanup(true);
        }
        std::string bgName = "World" + std::to_string(world) + ".png";
        auto bg = CCSprite::create(Mod::get()->expandSpriteName(bgName).data());
        if (!bg) bg = CCSprite::create("World1.png"_spr);
        if (bg) {
            bg->setID("world-bg");
            bg->setAnchorPoint({0.5f, 0.5f});
            bg->setPosition({ win.width / 2, win.height / 2 });
            bg->setScaleX(win.width / bg->getContentSize().width);
            bg->setScaleY(win.height / bg->getContentSize().height);
            this->addChild(bg, -1);
        }

        // Cap nhat chu tieu de
        if (auto title = static_cast<CCLabelBMFont*>(this->getChildByID("world-name"))) {
            title->setString(currentInfo.title.c_str());
        }
        if (auto sub = static_cast<CCLabelBMFont*>(this->getChildByID("funny-text"))) {
            sub->setString(currentInfo.desc.c_str());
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
                std::string_view id = btn->getID();
                if (id.rfind("lvl-", 0) == 0) {
                    menu->removeChild(btn, true);
                }
            }
        }

        auto lvls = getWorldLevels(win.width, win.height, m_currentWorld);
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
            // Mo khoa quai 1 mac dinh, cac quai sau mo khi thang quai ngay truoc no
            bool unlocked = (e.order == 1) ||
                (e.order >= 2 && static_cast<size_t>(e.order - 2) < lvls.size() &&
                 completed.count(lvls[e.order - 2].levelID) > 0);

            if (i == lvls.size() - 1 && completed.count(e.levelID) > 0) {
                bossDefeated = true;
            }

            // Luon hien thi ca quai vat bi khoa (khong an di)
            const char* frame = unlocked
                ? "worldLevelBtn_001.png"_spr
                : "worldLevelBtn_locked_001.png"_spr;
            auto spr = CCSprite::createWithSpriteFrameName(frame);
            
            // Du phong neu thieu sprite sheet cua mod thi dung icon game goc & lam toi mau khi khoa
            if (!spr) {
                spr = CCSprite::createWithSpriteFrameName(unlocked ? "GJ_playBtn2_001.png" : "GJ_lock_001.png");
                if (!spr) spr = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");
                if (!unlocked && spr) {
                    spr->setColor({110, 110, 110});
                }
            }

            // Boss cuoi moi World to hon
            if (i == lvls.size() - 1 && spr) {
                spr->setScale(1.4f);
            } else if (spr) {
                spr->setScale(0.9f);
            }

            auto btn = CCMenuItemSpriteExtra::create(spr, nullptr, this, menu_selector(WorldsLayer::onWorld));
            btn->setID("lvl-" + std::to_string(e.levelID));
            btn->setTag(e.levelID);
            btn->setPosition({e.x, e.y});
            btn->setEnabled(unlocked); // Khoa bam neu chua danh thang con truoc
            menu->addChild(btn);
        }

        // Cap nhat hien thi 2 nut mui ten chuyen World trai/phai
        if (auto leftBtn = menu->getChildByID("prev-world-btn")) {
            // Hien nut trai khi dang o World 2 tro len de quay lai choi World cu
            leftBtn->setVisible(m_currentWorld > 1);
        }
        if (auto rightBtn = menu->getChildByID("next-world-btn")) {
            // Chi hien nut phai khi DA DANH THANG BOSS World hien tai va chua phai World cuoi (World 8)
            rightBtn->setVisible(bossDefeated && m_currentWorld < 8);
        }
    }

    void onPrevWorld(CCObject*) {
        if (m_currentWorld > 1) {
            this->loadWorld(m_currentWorld - 1);
        }
    }

    void onNextWorld(CCObject*) {
        if (m_currentWorld < 8) {
            this->loadWorld(m_currentWorld + 1);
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
        auto lvls = getWorldLevels(win.width, win.height, m_currentWorld);
        for (const auto& e : lvls) {
            if (e.levelID == id) {
                s_delegate.wlvl = e;
                break;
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

        if (!mapBtn) {
            for (auto child : CCArrayExt<CCNode*>(this->getChildren())) {
                if (auto menu = typeinfo_cast<CCMenu*>(child)) {
                    for (auto item : CCArrayExt<CCNode*>(menu->getChildren())) {
                        if (auto btn = typeinfo_cast<CCMenuItemSpriteExtra*>(item)) {
                            std::string_view idView = btn->getID();
                            if (idView.find("map") != std::string_view::npos) {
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
        CCDirector::get()->replaceScene(CCTransitionFade::create(0.5f, WorldsLayer::scene(1)));
    }
};
