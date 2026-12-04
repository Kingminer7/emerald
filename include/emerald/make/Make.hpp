#pragma once

#include <concepts>
#include <emerald/ui/MiniLayer.hpp>
#include <emerald/ui/DragButton.hpp>
#include <Geode/Geode.hpp>
#include <Geode/ui/Toggler.hpp>

#if __has_include(<alphalaneous.alphas-ui-pack/API.hpp>)
#define EMERALD_HAS_AUP
#include <alphalaneous.alphas-ui-pack/API.hpp>
#endif

#include "Macros.hpp"

namespace emerald::make {
    template <class T, class Derived>
    class MakeBase;

    template <class T>
    class Make : public MakeBase<T, Make<T>> {
    public:
        explicit Make(T* obj) : MakeBase<T, Make>(obj) {}
        explicit Make(geode::Ref<T> const& obj) : MakeBase<T, Make>(obj) {}
    };

    template <class T, class Derived>
    class MakeBase {
    protected:
        T* m_obj = nullptr;

        Derived& self() noexcept {
            return static_cast<Derived&>(*this);
        }
    public:
        explicit MakeBase(T* obj) : m_obj(obj) {}
        explicit MakeBase(geode::Ref<T> obj) : m_obj(obj) {}

        #include "internal/cocos/CCObject.inc"
        #include "internal/cocos/CCNode.inc"
        #include "internal/cocos/CCProtocols.inc"
        #include "internal/cocos/CCLayer.inc"
        #include "internal/cocos/CCSprite.inc"
        #include "internal/cocos/CCMenu.inc"
        #include "internal/cocos/CCProgressTimer.inc"

        #include "internal/gd/SimplePlayer.inc"

        #include "internal/geode/Border.inc"
        #include "internal/geode/Button.inc"
        #include "internal/geode/ButtonBackgroundSprite.inc"
        #include "internal/geode/BoxedLabel.inc"
        #include "internal/geode/Label.inc"
        #include "internal/geode/Layout.inc"
        #include "internal/geode/NineSlice.inc"
        #include "internal/geode/PregressBar.inc"
        #include "internal/geode/ScrollLayer.inc"
        #include "internal/geode/SliderNode.inc"
        #include "internal/geode/TextAreas.inc"
        #include "internal/geode/TextInput.inc"
        #include "internal/geode/Toggler.inc"

        #include "internal/geode/EmeraldNodes.inc"

        #ifdef EMERALD_HAS_AUP
        #include "internal/aup/AdvancedScrollBar.inc"
        #include "internal/aup/AdvancedScrollLayer.inc"
        #include "internal/aup/MirrorNode.inc"
        #include "internal/aup/RenderNode.inc"
        #include "internal/aup/Misc.inc"
        #endif

        #include "internal/Misc.inc"

        T* get() {
            return m_obj;
        }

        geode::Ref<T> ref() {
            return Ref(m_obj);
        }

        explicit operator bool() const noexcept {
            return m_obj != nullptr;
        }

        T* operator->() const noexcept {
            return m_obj;
        }

        T* operator*() const noexcept {
            return m_obj;
        }

        bool operator==(Derived const& other) const noexcept {
            return m_obj == other.m_obj;
        }

        bool operator==(cocos2d::CCObject const* other) const noexcept {
            return m_obj == other;
        }

        bool operator==(std::nullptr_t) const noexcept {
            return m_obj == nullptr;
        }

        operator T*() const { return m_obj; }
    };

    template <class T>
    class NPMake {
    protected:
        T m_obj;
    public:
        explicit NPMake(const T& obj) : m_obj(obj) {}
        explicit NPMake(T&& obj) : m_obj(std::move(obj)) {}
        template <typename ...Args>
        explicit NPMake(Args... args) : m_obj{args...} {}

        #include "internal/geode/MDConfig.inc"

        #ifdef EMERALD_HAS_AUP
        #include "internal/aup/ScrollBarStyle.inc"
        #endif

        T& get() {
            return m_obj;
        }

        T move() {
            return std::move(m_obj);
        }

        T& operator->() const noexcept {
            return m_obj;
        }

        T& operator*() const noexcept {
            return m_obj;
        }

        operator T&() const { return m_obj; }
    };
}

#undef callBase
#undef callBaseTo
#undef callBaseWithReqs
#undef call
#undef callP
#undef callPT
#undef callPWithReqs
#undef withOther
#undef withOtherC
#undef createP
#undef createPWithReqs
#undef setMember
#undef npCallBase
#undef npCallP
#undef npSetMember
#undef npWithOther