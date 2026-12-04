#pragma once

withOther(cocos2d::CCProgressTimer, withSprite, cocos2d::CCSprite*, sprite, this->m_obj->getSprite())
callP(cocos2d::CCProgressTimer, percent, setPercentage, (float percent), (percent))
callP(cocos2d::CCProgressTimer, sprite, setSprite, (cocos2d::CCSprite* sprite), (sprite))
callP(cocos2d::CCProgressTimer, type, setType, (cocos2d::CCProgressTimerType type), (type))
callP(cocos2d::CCProgressTimer, reverseProg, setReverseProgress, (bool reverse), (reverse))
callP(cocos2d::CCProgressTimer, reverseDir, setReverseDirecton, (bool reverse), (reverse))