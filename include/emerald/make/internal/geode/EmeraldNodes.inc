#pragma once

callBaseTo(cocos2d::CCLayer, intoMiniLayer, (cocos2d::CCNode* closeBtn), ui::MiniLayer<T>) {
    if (this->m_obj) return Make<ui::MiniLayer<T>>(ui::MiniLayer<T>::create(m_obj, closeBtn));
    return Make<ui::MiniLayer<T>>(nullptr);
}

callP(ui::DragButton, smooth, setSmooth, (bool smooth), (smooth))
callP(ui::DragButton, smoothRate, setSmoothRate, (float rate), (rate))
callP(ui::DragButton, setOnMove, setMoveCallback, (ui::DragButton::ButtonMoveCallback callback), (std::move(callback)))
callPT(ui::DragButton, onMove, addMoveCallback, Callback, (geode::ZStringView id, Callback&& callback, int priority = 0), (id, std::forward<Callback>(callback), priority))
