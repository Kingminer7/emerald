#pragma once

call(alpha::ui::MirrorNode, initFBO, initFBO)
call(alpha::ui::MirrorNode, render, render)
call(alpha::ui::MirrorNode, resetFBO, resetFBO)
callP(alpha::ui::MirrorNode, renderUpdate, renderUpdate, (float dt), (dt))
callP(alpha::ui::MirrorNode, showOriginal, showOriginal, (bool show), (show))
callP(alpha::ui::MirrorNode, node, setNode, (cocos2d::CCNode* node), (node))
withOtherC(alpha::ui::MirrorNode, withNode, cocos2d::CCNode*, node, this->m_obj->getNode())
callP(alpha::ui::MirrorNode, nodeTransform, setNodeTransform, (const cocos2d::CCAffineTransform& transform), (transform))
callP(alpha::ui::MirrorNode, ownsNode, setOwnsNode, (bool owns), (owns))
callP(alpha::ui::MirrorNode, viewportSize, setViewportSize, (const cocos2d::CCSize& size), (size))
callBase(alpha::ui::MirrorNode, captureTexture, (geode::Function<void(cocos2d::CCTexture2D* tex)> withTexture)) {
    if (this->m_obj) withTexture(m_obj->captureTexture());
    return this->self();
}
callBase(alpha::ui::MirrorNode, captureSprite, (geode::Function<void(cocos2d::CCSprite* sprite)> withSprite)) {
    if (this->m_obj) withTexture(m_obj->captureSprite());
    return this->self();
}
callBase(alpha::ui::MirrorNode, captureImage, (geode::Function<void(alpha::ui::Image* image)> withImage)) {
    if (this->m_obj) withImage(m_obj->captureImage());
    return this->self();
}