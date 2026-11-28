#include <emerald/Prelude.hpp>
#include <emerald/make/Make.hpp>
#include <emerald/nodes/ThanksPopup.hpp>

using namespace geode::prelude;
using namespace emerald::prelude;

bool ThanksPopup::init(Style style) {
    if (!PagedPopup::init(1, 320.f, 250.f, getBackgroundSprite(style))) return false;
    addExtraBackground(m_mainLayer, style);

    Make(m_leftBtn).withDisplayNodeCast<CCSprite>([style](auto spr) {
        spr.frameName(style == Style::Geode ? "GJ_arrow_02_001.png" : "GJ_arrow_01_001.png");
    });

    Make(m_rightBtn).withDisplayNodeCast<CCSprite>([style](auto spr) {
        spr.frameName(style == Style::Geode ? "GJ_arrow_02_001.png" : "GJ_arrow_01_001.png");
    });


    return true;
}

ThanksPopup* ThanksPopup::create(Style style) {
    auto ret = new ThanksPopup();
    if (!ret->init(style)) {
        delete ret;
        return nullptr;
    }
    ret->autorelease();
    return ret;
}
