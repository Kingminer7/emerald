#pragma once

call(alpha::ui::RenderNode, initFBO, initFBO)
call(alpha::ui::RenderNode, render, render)
call(alpha::ui::RenderNode, resetFBO, resetFBO)
callP(alpha::ui::RenderNode, renderUpdate, renderUpdate, (float dt), (dt))
withOtherC(alpha::ui::RenderNode, withNode, cocos2d::CCNode*, node, this->m_obj->getNode())