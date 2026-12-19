#include "../layers/ImportPopup.h"

#include <Geode/modify/MenuLayer.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    void onGeometrizeButton(CCObject*) {
        if (auto* popup = ImportPopup::create({0.f, 0.f})) {
            popup->show();
        }
    }

    bool init() {
        if (!MenuLayer::init()) return false;

        auto* spr = CCSprite::create("geometrize2gd.png"_spr);
        if (!spr) {
            spr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
        }

        auto* btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(MyMenuLayer::onGeometrizeButton)
        );
        btn->setID("geometrize2gd-menu-btn"_spr);

        if (auto* bottomMenu = this->getChildByID("bottom-menu")) {
            bottomMenu->addChild(btn);
            bottomMenu->updateLayout();
        }

        return true;
    }
};
