#pragma once

withOther(alpha::ui::AdvancedScrollLayer, withContentLayer, alpha::ui::ScrollContent*, layer, this->m_obj->getContentLayer())
callP(alpha::ui::AdvancedScrollLayer, scrollX, setScrollX, (float x, bool smooth = false), (x, smooth));
callP(alpha::ui::AdvancedScrollLayer, scrollY, setScrollY, (float y, bool smooth = false), (y, smooth));
callP(alpha::ui::AdvancedScrollLayer, offsetScrollX, offsetScrollX, (float x), (x));
callP(alpha::ui::AdvancedScrollLayer, offsetScrollY, offsetScrollY, (float y), (y));
callP(alpha::ui::AdvancedScrollLayer, offsetScroll, offsetScroll, (float x, float y), (x, y));
call(alpha::ui::AdvancedScrollLayer, forceCull, forceCull);
callP(alpha::ui::AdvancedScrollLayer, InnerContentSize, setInnerContentSize, (const cocos2d::CCSize& size), (size));
callP(alpha::ui::AdvancedScrollLayer, cullingMethod, setCullingMethod, (alpha::ui::AdvancedScrollLayer::CullingMethod method), (std::move(method)));
callP(alpha::ui::AdvancedScrollLayer, cullingEnabled, setCullingEnabled, (bool value), (value));
callP(alpha::ui::AdvancedScrollLayer, draggingEnabled, setDraggingEnabled, (bool value), (value));
callP(alpha::ui::AdvancedScrollLayer, keyboardEnabled, setKeyboardEnabled, (bool value), (value));
callP(alpha::ui::AdvancedScrollLayer, verticalScroll, setVerticalScroll, (bool value), (value));
callP(alpha::ui::AdvancedScrollLayer, horizontalScroll, setHorizontalScroll, (bool value), (value));
callP(alpha::ui::AdvancedScrollLayer, verticalScrollWheel, setVerticalScrollWheel, (bool value), (value));
callP(alpha::ui::AdvancedScrollLayer, horizontalScrollWheel, setHorizontalScrollWheel, (bool value), (value));
callP(alpha::ui::AdvancedScrollLayer, verticalScrollForHorizontal, setVerticalScrollForHorizontal, (bool value), (value));
callP(alpha::ui::AdvancedScrollLayer, overshoot, setOvershoot, (float value), (value));
callP(alpha::ui::AdvancedScrollLayer, friction, setFriction, (float value), (value));
callP(alpha::ui::AdvancedScrollLayer, minVelocity, setMinVelocity, (float value), (value));
callP(alpha::ui::AdvancedScrollLayer, minZoom, setMinZoom, (float value), (value));
callP(alpha::ui::AdvancedScrollLayer, maxZoom, setMaxZoom, (float value), (value));
callP(alpha::ui::AdvancedScrollLayer, setZoom, setZoom, (float zoom), (zoom));
callP(alpha::ui::AdvancedScrollLayer, allowZoom, allowZoom, (bool allow), (allow));
callP(alpha::ui::AdvancedScrollLayer, scrollDelta, setScrollDelta, (float value), (value));
callP(alpha::ui::AdvancedScrollLayer, zoom, zoom, (float zoom), (zoom));