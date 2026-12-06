#include <Geode/modify/LevelBrowserLayer.hpp>
#include <Geode/binding/LevelBrowserLayer.hpp>
#include <Geode/Geode.hpp>
#include <Geode/cocos/layers_scenes_transitions_nodes/CCTransition.h>

#include "ui/collablayer/CollabLayer.hpp"

using namespace geode::prelude;

class $modify(MyLevelBrowserLayer, LevelBrowserLayer) {
    bool init(GJSearchObject* object) {
        if (!LevelBrowserLayer::init(object))
            return false;

        auto bottomMenu = this->getChildByID("bottom-menu");
        if (!bottomMenu) {
            log::info("bottom-menu was not found");
            return true;
        }

        auto btnSprite = CCSprite::create("button.png"_spr);
        btnSprite->setScale(0.4f);
        if (!btnSprite) {
            log::info("button.png was not found");
            btnSprite = CCSprite::create("logo.png"_spr);
            btnSprite->setScale(0.1f);
            return true;
        }
       

        auto MPbutton = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(MyLevelBrowserLayer::onMyButton)
        );

        MPbutton->setPosition(bottomMenu->getContentSize().width * 0.5f, 40.f);

        bottomMenu->addChild(MPbutton);

        return true;
    }

    void onMyButton(CCObject* sender) {
        auto collabLayer = CollabLayer::create();
        auto scene = CCScene::create();
        scene->addChild(collabLayer);

        auto transition = CCTransitionFade::create(0.5f, scene);

        CCDirector::sharedDirector()->replaceScene(transition);
    }
};