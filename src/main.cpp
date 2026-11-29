#include <Geode/Geode.hpp>
#include <Geode/modify/CreatorLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <set>
#include <cmath>
#include "levels.hpp"

using namespace geode::prelude;

// Lưu tiến độ riêng của mod (giúp chơi lại từ con số 0, không bị tính các map đã thắng ngoài menu Search)
static bool isLevelClearedInMod(int world, int levelID) {
    return Mod::get()->getSavedValue<bool>(fmt::format("cleared-w{}-{}", world, levelID), false);
}

static void markLevelClearedInMod(int world, int levelID) {
    Mod::get()->setSavedValue<bool>(fmt::format("cleared-w{}-{}", world, levelID), true);
}

// Lưu trạng thái màn đang chơi từ Worlds để khi thắng tự động mở khóa quái tiếp theo
static int s_activeWorld = 0;
static int s_activeLevelID = 0;
static int s_justUnlockedOrder = -1;

class WorldLvl : public LevelDownloadDelegate {
public:
    WorldLevel wlvl;
    int worldNum = 1;

    void levelDownloadFinished(GJGameLevel* level) override {
        GameLevelManager::get()->m_levelDownloadDelegate = nullptr;
        if (!level) return;
        if (!wlvl.authorName.empty() && level->m_creatorName.empty()) {
            level->m_creatorName = wlvl.authorName;
        }
        s_activeWorld = worldNum;
        s_activeLevelID = level->m_levelID.value();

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

// Bắt sự kiện đánh thắng màn chơi để lưu tiến độ từ con số 0
class $modify(MyWorldPlayLayer, PlayLayer) {
    void levelComplete() {
        PlayLayer::levelComplete();
        if (s_activeWorld > 0 && m_level && m_level->m_levelID.value() == s_activeLevelID) {
            if (!isLevelClearedInMod(s_activeWorld, s_activeLevelID)) {
                markLevelClearedInMod(s_activeWorld, s_activeLevelID);
                // Đánh dấu thứ tự quái vật tiếp theo vừa được mở khóa để chạy hiệu ứng xuất hiện
                auto win = CCDirector::get()->getWinSize();
                auto lvls = getWorldLevels(win.width, win.height, s_activeWorld);
                for (const auto& e : lvls) {
                    if (e.levelID == s_activeLevelID) {
                        s_justUnlockedOrder = e.order + 1;
                        break;
                    }
                }
            }
        }
    }
};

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
        this->addChild(menu, 2);

        // Nút Info
        auto infoSpr = CCSprite::createWithSpriteFrameName("GJ_infoBtn_001.png");
        infoSpr->setScale(0.8f);
        auto infoBtn = CCMenuItemSpriteExtra::create(infoSpr, nullptr, this, menu_selector(WorldsLayer::onInfo));
        infoBtn->setID("info-btn");
        infoBtn->setPosition({ win.width - infoSpr->getContentSize().width / 2 - 10.f,
                               win.height - infoSpr->getContentSize().height / 2 - 10.f });
        menu->addChild(infoBtn);

        // Nút Reset tiến độ (chơi lại từ con số 0 bất cứ lúc nào)
        auto resetSpr = CCSprite::createWithSpriteFrameName("GJ_replayBtn_001.png");
        resetSpr->setScale(0.55f);
        auto resetBtn = CCMenuItemSpriteExtra::create(resetSpr, nullptr, this, menu_selector(WorldsLayer::onResetProgress));
        resetBtn->setID("reset-btn");
        resetBtn->setPosition({ win.width - infoSpr->getContentSize().width - 35.f,
                                win.height - infoSpr->getContentSize().height / 2 - 10.f });
        menu->addChild(resetBtn);

        // Nút Back
        auto backSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        auto backBtn = CCMenuItemSpriteExtra::create(backSpr, nullptr, this, menu_selector(WorldsLayer::onBack));
        backBtn->setPosition({30.f, win.height - 30.f});
        backBtn->setID("back-btn");
        menu->addChild(backBtn);

        // Nút chuyển World BÊN TRÁI (giống nút chuyển Main Level)
        auto leftSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        auto leftBtn = CCMenuItemSpriteExtra::create(leftSpr, nullptr, this, menu_selector(WorldsLayer::onPrevWorld));
        leftBtn->setID("prev-world-btn");
        leftBtn->setPosition({ 25.f, win.height / 2 });
        menu->addChild(leftBtn);

        // Nút chuyển World BÊN PHẢI (lật ngang mũi tên cho giống Main Level)
        auto rightSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        rightSpr->setFlipX(true);
        auto rightBtn = CCMenuItemSpriteExtra::create(rightSpr, nullptr, this, menu_selector(WorldsLayer::onNextWorld));
        rightBtn->setID("next-world-btn");
        rightBtn->setPosition({ win.width - 25.f, win.height / 2 });
        menu->addChild(rightBtn);

        // Tiêu đề World
        auto title = CCLabelBMFont::create("W1", "bigFont.fnt");
        title->setID("world-name");
        title->setPosition({ win.width / 2, win.height - 25.f });
        title->setScale(0.6f);
        this->addChild(title, 3);

        // Mô tả phụ bên dưới
        auto funnytext = CCLabelBMFont::create("", "bigFont.fnt");
        funnytext->setID("funny-text");
        funnytext->setPosition({ win.width / 2, 22.f });
        funnytext->setScale(0.38f);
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
        if (world >= 1 && world <= static_cast<int>(worlds.size())) {
            titleStr = worlds[world - 1].title;
            descStr = worlds[world - 1].desc;
        }

        // Cập nhật hình nền
        if (auto oldBg = this->getChildByID("world-bg")) {
            oldBg->removeFromParentAndCleanup(true);
        }
        auto bg = CCSprite::create("World1.png"_spr);
        if (bg) {
            bg->setID("world-bg");
            bg->setAnchorPoint({0.5f, 0.5f});
            bg->setPosition({ win.width / 2, win.height / 2 });
            bg->setScaleX(win.width / bg->getContentSize().width);
            bg->setScaleY(win.height / bg->getContentSize().height);
            this->addChild(bg, -1);
        }

        if (auto title = static_cast<CCLabelBMFont*>(this->getChildByID("world-name"))) {
            title->setString(titleStr.c_str());
        }
        if (auto sub = static_cast<CCLabelBMFont*>(this->getChildByID("funny-text"))) {
            sub->setString(descStr.c_str());
        }

        this->refreshLvls(0);
    }

    // Vẽ chuỗi chấm nhỏ nối giữa 2 quái vật giống hệt Gauntlet
    void drawGauntletDots(CCPoint start, CCPoint end, bool unlocked, bool animate) {
        float dx = end.x - start.x;
        float dy = end.y - start.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        int dotCount = static_cast<int>(dist / 18.f); // Khoảng cách mỗi chấm 18px
        if (dotCount < 2) return;

        for (int j = 1; j < dotCount; ++j) {
            float t = static_cast<float>(j) / static_cast<float>(dotCount);
            CCPoint pos = { start.x + dx * t, start.y + dy * t };

            auto dot = CCSprite::createWithSpriteFrameName("gj_pathDot_001.png");
            if (!dot) {
                dot = CCSprite::createWithSpriteFrameName("uiDot_001.png");
            }
            if (!dot) continue;

            dot->setID("gauntlet-dot");
            dot->setPosition(pos);
            dot->setScale(0.55f);

            if (unlocked) {
                dot->setColor({255, 255, 255});
                if (animate) {
                    dot->setOpacity(0);
                    dot->runAction(CCSequence::create(
                        CCDelayTime::create(0.08f * j),
                        CCFadeTo::create(0.2f, 255),
                        nullptr
                    ));
                } else {
                    dot->setOpacity(255);
                }
            } else {
                // Chấm dẫn tới quái chưa mở khóa sẽ mờ đi
                dot->setColor({100, 100, 100});
                dot->setOpacity(110);
            }

            this->addChild(dot, 1);
        }
    }

    void refreshLvls(float) {
        auto win = CCDirector::get()->getWinSize();
        auto menu = static_cast<CCMenu*>(this->getChildByID("world-menu"));
        if (!menu) return;

        bool hasAnim = (s_justUnlockedOrder != -1);

        // Xóa các chấm Gauntlet cũ
        auto layerChildren = this->getChildren();
        if (layerChildren && layerChildren->count() > 0) {
            for (int i = static_cast<int>(layerChildren->count()) - 1; i >= 0; --i) {
                auto node = static_cast<CCNode*>(layerChildren->objectAtIndex(i));
                if (std::string_view(node->getID()) == "gauntlet-dot") {
                    this->removeChild(node, true);
                }
            }
        }

        // Xóa các nút quái vật cũ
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
        bool bossDefeated = false;

        for (size_t i = 0; i < lvls.size(); ++i) {
            const auto& e = lvls[i];
            bool cleared = isLevelClearedInMod(m_currentWorld, e.levelID);
            bool unlocked = (e.order == 1) ||
                (e.order >= 2 && static_cast<size_t>(e.order - 2) < lvls.size() &&
                 isLevelClearedInMod(m_currentWorld, lvls[e.order - 2].levelID));

            bool isNewlyUnlocked = (hasAnim && e.order == s_justUnlockedOrder);

            // Vẽ đường chấm nhỏ nối từ quái trước tới quái hiện tại (giống Gauntlet)
            if (i > 0) {
                drawGauntletDots({lvls[i - 1].x, lvls[i - 1].y}, {e.x, e.y}, unlocked, isNewlyUnlocked);
            }

            if (i == lvls.size() - 1 && cleared) {
                bossDefeated = true;
            }

            // Hiển thị quái vật (mở khóa sáng màu / bị khóa hiện ổ khóa tối màu)
            const char* frame = unlocked
                ? "worldLevelBtn_001.png"_spr
                : "worldLevelBtn_locked_001.png"_spr;
            auto spr = CCSprite::createWithSpriteFrameName(frame);

            if (!spr) {
                spr = CCSprite::createWithSpriteFrameName(unlocked ? "GJ_playBtn2_001.png" : "GJ_lock_001.png");
                if (!spr) spr = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");
                if (!unlocked && spr) {
                    spr->setColor({110, 110, 110});
                }
            }

            float targetScale = (i == lvls.size() - 1) ? 1.4f : 0.9f;
            if (spr) {
                spr->setScale(targetScale);
            }

            auto btn = CCMenuItemSpriteExtra::create(spr, nullptr, this, menu_selector(WorldsLayer::onWorld));
            btn->setID("lvl-" + std::to_string(e.levelID));
            btn->setTag(e.levelID);
            btn->setPosition({e.x, e.y});
            btn->setEnabled(unlocked);

            // Hiệu ứng xuất hiện nảy ra sau khi các chấm chạy tới nơi
            if (isNewlyUnlocked) {
                btn->setScale(0.01f);
                btn->runAction(CCSequence::create(
                    CCDelayTime::create(0.45f),
                    CCEaseBackOut::create(CCScaleTo::create(0.35f, 1.0f)),
                    nullptr
                ));
            }

            menu->addChild(btn);
        }

        if (hasAnim) {
            s_justUnlockedOrder = -1;
        }

        // Cập nhật 2 nút mũi tên chuyển World trái/phải
        if (auto leftBtn = menu->getChildByID("prev-world-btn")) {
            leftBtn->setVisible(m_currentWorld > 1);
        }
        if (auto rightBtn = menu->getChildByID("next-world-btn")) {
            rightBtn->setVisible(bossDefeated && m_currentWorld < 8);
        }
    }

    void onResetProgress(CCObject*) {
        geode::createQuickPopup(
            "Reset Progress",
            "Reset all Worlds progress to 0% and start over?",
            "Cancel", "Reset",
            [this](auto, bool btn2) {
                if (btn2) {
                    auto win = CCDirector::get()->getWinSize();
                    for (int w = 1; w <= 8; ++w) {
                        auto lvls = getWorldLevels(win.width, win.height, w);
                        for (const auto& e : lvls) {
                            Mod::get()->setSavedValue<bool>(fmt::format("cleared-w{}-{}", w, e.levelID), false);
                        }
                    }
                    s_justUnlockedOrder = -1;
                    this->loadWorld(1);
                }
            }
        );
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
                s_delegate.worldNum = m_currentWorld;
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
                            if (std::string_view(btn->getID()).find("map") != std::string_view::npos) {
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
