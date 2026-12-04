#include <emerald/ui/DragButton.hpp>

#include <emerald/utils/IDs.hpp>
#include <Geode/Geode.hpp>
#include <utility>

using namespace geode::prelude;
using namespace emerald::ui;

inline float getWorldScale(CCNode* node) {
    if (node->getParent()) return node->getScale() * getWorldScale(node->getParent());
    return node->getScale();
}

struct DragButton::Impl {
    bool m_smooth = false;
    float m_smoothRate = 10.f;
    ClampMode m_clampMode = ClampMode::Window;

    CCPoint m_targetPos{0, 0};
    bool m_hasMoved = false;

    ListenerHandle m_moveListener;
};

bool DragButton::ccTouchBegan(CCTouch* touch, CCEvent* event) {
    if (!nodeIsVisible(this)) return false;

    float multiplier = getTouchMultiplier();

    float width = getContentWidth();
    float height = getContentHeight();

    float scaledWidth = width * multiplier;
    float scaledHeight = height * multiplier;

    float dx = (scaledWidth - width) * 0.5f;
    float dy = (scaledHeight - height) * 0.5f;

    auto rect = CCRect{-dx, -dy, scaledWidth, scaledHeight};

    if (rect.containsPoint(convertToNodeSpace(touch->getLocation()))) {
        m_impl->m_hasMoved = false;
        m_impl->m_targetPos = getPosition();
        selected();
        return true;
    }
    return false;
}

void DragButton::ccTouchMoved(CCTouch* touch, CCEvent* event) {
    auto scale = m_pParent ? getWorldScale(m_pParent) : 1.f;
    if (!m_impl->m_hasMoved) {
        if ((touch->getLocation() - touch->getStartLocation()).getLength() > 3.f * scale) {
            m_impl->m_hasMoved = true;
        } else {
            return;
        }
    }
    m_impl->m_targetPos += touch->getDelta() / scale;
    if (m_impl->m_clampMode == ClampMode::Window) {
        const auto max = CCDirector::get()->getWinSize();
        auto inWorld = getParent()->convertToWorldSpace(m_impl->m_targetPos);
        inWorld.x = std::clamp(inWorld.x, 0.f, max.width);
        inWorld.y = std::clamp(inWorld.y, 0.f, max.height);
        m_impl->m_targetPos = getParent()->convertToNodeSpace(inWorld);
    } else if (m_impl->m_clampMode == ClampMode::Parent && m_pParent) {
        const CCPoint max = m_pParent->getContentSize();
        m_impl->m_targetPos.x = std::clamp(m_impl->m_targetPos.x, 0.f, max.x);
        m_impl->m_targetPos.y = std::clamp(m_impl->m_targetPos.y, 0.f, max.y);
    }
    DragButton::MovedEvent(this).send(m_impl->m_targetPos);
}

void DragButton::ccTouchEnded(CCTouch* touch, CCEvent* event) {
    const auto& pos = m_impl->m_targetPos;
    unselected();
    if (m_impl->m_hasMoved) return;
    activate();
    setPosition(pos);
}

void DragButton::ccTouchCancelled(CCTouch* touch, CCEvent* event) {
    const auto& pos = m_obPosition;
    unselected();
    setPosition(pos);
}

void DragButton::update(const float delta) {
    if (m_impl->m_smooth) {
        setPosition(CCPoint{
            std::lerp(getPositionX(), m_impl->m_targetPos.x, m_impl->m_smoothRate * delta),
            std::lerp(getPositionY(), m_impl->m_targetPos.y, m_impl->m_smoothRate * delta)
        });
    } else {
        setPosition(m_impl->m_targetPos);
    }
}

const CCPoint& DragButton::getTargetPosition() const {
    return m_impl->m_targetPos;
}

bool DragButton::isSmooth() const {
    return m_impl->m_smooth;
}

void DragButton::setSmooth(const bool smooth) {
    m_impl->m_smooth = smooth;
}

float DragButton::getSmoothRate() const {
    return m_impl->m_smoothRate;
}

void DragButton::setSmoothRate(const float smoothRate) {
    m_impl->m_smoothRate = smoothRate;
}

void DragButton::setMoveCallback(ButtonMoveCallback moveCallback) {
    m_impl->m_moveListener = DragButton::MovedEvent(this).listen([this, moveCallback = std::move(moveCallback)](const auto& pos){
        moveCallback(this, pos);
    });
}   

DragButton* DragButton::create(ButtonCallback activateCallback) {
    auto ret = new DragButton();
    if (ret->init(std::move(activateCallback))) {
        ret->autorelease();
        ret->scheduleUpdate();
        return ret;
    }
    delete ret;
    return nullptr;
}

DragButton* DragButton::createWithNode(CCNode* node, ButtonCallback activateCallback) {
    auto ret = new DragButton();
    if (ret->initWithNode(node, std::move(activateCallback))) {
        ret->autorelease();
        ret->scheduleUpdate();
        return ret;
    }
    delete ret;
    return nullptr;
}

DragButton* DragButton::createWithSprite(ZStringView fileName, ButtonCallback activateCallback) {
    auto ret = new DragButton();
    if (ret->initWithSprite(fileName, std::move(activateCallback))) {
        ret->autorelease();
        ret->scheduleUpdate();
        return ret;
    }
    delete ret;
    return nullptr;
}

DragButton* DragButton::createWithSpriteFrameName(ZStringView frameName, ButtonCallback activateCallback) {
    auto ret = new DragButton();
    if (ret->initWithSpriteFrameName(frameName,std::move(activateCallback))) {
        ret->autorelease();
        ret->scheduleUpdate();
        return ret;
    }
    delete ret;
    return nullptr;
}

DragButton* DragButton::createWithLabel(ZStringView text, ZStringView font, ButtonCallback activateCallback) {
    auto ret = new DragButton();
    if (ret->initWithLabel(text, font, std::move(activateCallback))) {
        ret->autorelease();
        ret->scheduleUpdate();
        return ret;
    }
    delete ret;
    return nullptr;
}

DragButton::DragButton() : m_impl(std::make_unique<Impl>()) {}
DragButton::~DragButton() {}

#ifdef EMERALD_DEVTOOLS
#include <geode.devtools/API.hpp>

void DragButton::registerDevTools() {
    log::warn("(Emerald) EMERALD_DEVTOOLS is defined. Make sure to remove the definition before publishing your mod");
    devtools::registerNode<DragButton>([](DragButton* node) {
        devtools::label("Drag Button");
        devtools::enumerable("Clamp Mode", node->m_impl->m_clampMode, {
            { ClampMode::None, "None" },
            { ClampMode::Parent, "Parent" },
            { ClampMode::Window, "Window" }
        });
        devtools::property("Smooth", node->m_impl->m_smooth);
        devtools::sameLine();
        devtools::property("Rate", node->m_impl->m_smoothRate);
    });
}

$on_mod(Loaded) {
    devtools::waitForDevTools([] {
        DragButton::registerDevTools();
    });
}

#endif
