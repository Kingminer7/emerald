#pragma once

callBase(alpha::ui::Image, saveToFile, (asp::fs::PathView path, geode::Function<void(geode::Result<> res)> withResult)) {
    if (this->m_obj) withResult(this->m_obj->saveToFile(path));
    return this->self();
}

withOther(alpha::ui::ScrollBarElement, withScrollbar, alpha::ui::AdvancedScrollBar*, bar, m_obj->getScrollbar())
withOther(alpha::ui::ScrollContent, withScrollLayer, alpha::ui::AdvancedScrollLayer*, layer, m_obj->getScrollLayer())

callP(alpha::ui::BasicScrollArrow, arrowColor, setArrowColor, (const cocos2d::ccColor4B& color), (color))
callP(alpha::ui::BasicScrollArrow, clickColor, setClickColor, (const cocos2d::ccColor4B& color), (color))

callP(alpha::ui::BasicScrollHandle, backgroundColor, setBackgroundColor, (const cocos2d::ccColor4B& color), (color))
callP(alpha::ui::BasicScrollHandle, hoverColor, setHoverColor, (const cocos2d::ccColor4B& color), (color))
callP(alpha::ui::BasicScrollHandle, clickColor, setClickColor, (const cocos2d::ccColor4B& color), (color))

callP(alpha::ui::BasicScrollTrack, backgroundColor, setBackgroundColor, (const cocos2d::ccColor4B& color), (color))
callP(alpha::ui::BasicScrollTrack, clickColor, setClickColor, (const cocos2d::ccColor4B& color), (color))

callP(alpha::ui::RoundedScrollHandle, backgroundColor, setBackgroundColor, (const cocos2d::ccColor4B& color), (color))
callP(alpha::ui::RoundedScrollHandle, hoverColor, setHoverColor, (const cocos2d::ccColor4B& color), (color))
callP(alpha::ui::RoundedScrollHandle, clickColor, setClickColor, (const cocos2d::ccColor4B& color), (color))

callP(alpha::ui::RoundedScrollTrack, backgroundColor, setBackgroundColor, (const cocos2d::ccColor4B& color), (color))
callP(alpha::ui::RoundedScrollTrack, clickColor, setClickColor, (const cocos2d::ccColor4B& color), (color))

callP(alpha::ui::WindowsClassicArrow, backgroundColor, setBackgroundColor, (const cocos2d::ccColor4B& color), (color))
callP(alpha::ui::WindowsClassicArrow, arrowColor, setArrowColor, (const cocos2d::ccColor4B& color), (color))

callP(alpha::ui::WindowsClassicHandle, backgroundColor, setBackgroundColor, (const cocos2d::ccColor4B& color), (color))

callP(alpha::ui::WindowsClassicTrack, backgroundColor, setBackgroundColor, (const cocos2d::ccColor4B& color), (color))
callP(alpha::ui::WindowsClassicTrack, clickColor, setClickColor, (const cocos2d::ccColor4B& color), (color))