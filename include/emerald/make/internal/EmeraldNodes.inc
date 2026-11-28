#pragma once

callBaseTo(cocos2d::CCLayer, intoMiniLayer, (cocos2d::CCNode* closeBtn), nodes::MiniLayer<T>) {
    if (this->m_obj) return Make<nodes::MiniLayer<T>>(nodes::MiniLayer<T>::create(m_obj, closeBtn));
    return Make<nodes::MiniLayer<T>>(nullptr);
}

callP(nodes::DragButton, smooth, setSmooth, (bool smooth), (smooth))
callP(nodes::DragButton, smoothRate, setSmoothRate, (float rate), (rate))
callP(nodes::DragButton, setOnMove, setMoveCallback, (nodes::DragButton::ButtonMoveCallback callback), (std::move(callback)))
callPT(nodes::DragButton, onMove, addMoveCallback, Callback, (geode::ZStringView id, Callback&& callback, int priority = 0), (id, std::forward<Callback>(callback), priority))
