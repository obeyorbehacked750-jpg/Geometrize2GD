#include "../layers/ImportPopup.h"

#include <Geode/modify/CCScene.hpp>
#include <Geode/cocos/cocoa/CCObject.h>

using namespace geode::prelude;

namespace {
    class GeometrizeOverlayTarget : public CCObject {
    public:
        void onOpenPopup(CCObject*) {
            if (auto* popup = ImportPopup::create({0.f, 0.f})) {
                popup->show();
            }
        }
    };

    GeometrizeOverlayTarget& overlayTarget() {
        static GeometrizeOverlayTarget target;
        return target;
    }

    CCMenu* createOverlayMenu() {
        auto* spr = CCSprite::create("geometrize2gd.png"_spr);
        if (!spr) {
            spr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
        }

        auto* btn = CCMenuItemSpriteExtra::create(
            spr,
            &overlayTarget(),
            menu_selector(GeometrizeOverlayTarget::onOpenPopup)
        );
        btn->setID("geometrize2gd-global-btn"_spr);

        auto* menu = CCMenu::create();
        menu->setID("geometrize2gd-global-menu"_spr);
        menu->addChild(btn);

        auto* winSize = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({winSize.width - 36.f, 36.f});
        return menu;
    }
}

class $modify(MyCCScene, CCScene) {
    bool init() {
        if (!CCScene::init()) return false;

        auto* menu = createOverlayMenu();
        menu->setZOrder(9999);
        this->addChild(menu);

        return true;
    }
};
