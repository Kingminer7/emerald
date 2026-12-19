#pragma once

#include <Geode/cocos/base_nodes/CCNode.h>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/Layout.hpp>
#include <Geode/utils/ZStringView.hpp>
#include <emerald/utils/IDs.hpp>

/// Some basic styling stuff. Probably won't have much but it's nice to have
namespace emerald::ui::style {
    enum Style {
        Standard = 0,
        RobVibed2209 = 1,
        Geode = 2,
    };

    inline geode::ZStringView getBackgroundSprite(Style style) {
        switch (style) {
            case Standard: return "GJ_square01.png";
            case RobVibed2209: return "GJ_square07.png";
            case Geode: return "GE_square01.png"_gode;
        }
        // really shouldnt get here but i don't want a warning sooo
        return "";
    }

    inline void addExtraBackground(cocos2d::CCNode* node, Style style, bool copySizeLayout = true) {
        if (style != RobVibed2209) return;
        auto inner = geode::NineSlice::create("GJ_square06.png");
        inner->setID("background-inner");
        inner->setColor(cocos2d::ccColor3B{80, 87, 105});
        node->addChildAtPosition(inner, geode::Anchor::Center);
        if (copySizeLayout) {
            auto csl = node->getLayout<geode::CopySizeLayout>();
            if (!csl) {
                csl = geode::CopySizeLayout::create();
                node->setLayout(csl);
            }
            csl->add(inner);
            node->updateLayout();
        }
    }
}