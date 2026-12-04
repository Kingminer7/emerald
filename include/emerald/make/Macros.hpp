#define callBase(base, name, inP) \
    Derived name inP requires std::derived_from<T, base>

#define callBaseTo(base, name, inP, retT) \
    emerald::make::Make<retT> name inP requires std::derived_from<T, base>

#define callBaseWithReqs(base, name, inP, reqs) \
    Derived name inP requires (std::derived_from<T, base> && reqs)

#define call(base, name, method) \
    callBase(base, name, ()) { \
        if (this->m_obj) this->m_obj->method(); \
        return this->self(); \
    }

#define callP(base, name, method, inP, outP) \
    callBase(base, name, inP) { \
        if (this->m_obj) this->m_obj->method outP; \
        return this->self(); \
    }

#define callPT(base, name, method, templateName, inP, outP) \
    template <typename templateName> \
    callBase(base, name, inP) { \
        if (this->m_obj) this->m_obj->method outP; \
        return this->self(); \
    }

#define callPWithReqs(base, name, method, inP, outP, reqs) \
    callBaseWithReqs(base, name, inP, reqs) { \
        if (this->m_obj) this->m_obj->method outP; \
        return this->self(); \
    }

#define withOther(base, name, type, paramName, member) \
    callBase(base, name, (geode::Function<void(emerald::make::Make<type> paramName)> callback)) { \
        /* ReSharper disable once CppTemplateArgumentsCanBeDeduced */ \
        /* No, they in fact cannot be deduced. Thanks. */ \
        if (this->m_obj) callback(emerald::make::Make<type>(member)); \
        return this->self(); \
    }

#define withOtherC(base, name, type, paramName, member) \
    callBase(base, name, (geode::Function<void(emerald::make::Make<type> paramName)> callback)) { \
        /* ReSharper disable once CppTemplateArgumentsCanBeDeduced */ \
        /* No, they in fact cannot be deduced. Thanks. */ \
        if (this->m_obj) callback(emerald::make::Make<type>(member)); \
        return this->self(); \
    } \
    template <typename N = cocos2d::CCNode> \
    callBase(base, name##Cast, (geode::Function<void(emerald::make::Make<N> paramName)> callback)) { \
        /* ReSharper disable once CppTemplateArgumentsCanBeDeduced */ \
        /* No, they in fact cannot be deduced. Thanks. */ \
        if (this->m_obj) callback(emerald::make::Make<N>(static_cast<N*>(member))); \
        return this->self(); \
    }


// just for syntax stuff, the static is gonna be done in the class
#define createP(base, name, method, inP, outP) \
    callBase(base, name, inP) { \
        return Derived(T::method outP); \
    }

#define createPWithReqs(base, name, method, inP, outP, reqs) \
    callBaseWithReqs(base, name, inP, reqs) { \
        return Derived(T::method outP); \
    }

// members! cause robtop doesnt make getters/setters sometimes
// looking at you ccmise m_iconType
#define setMember(base, name, member, inP, outP) \
    callBase(base, name, inP) { \
        if (this->m_obj) this->m_obj->member = outP; \
        return this->self(); \
    }

// for NPMake
#define npCallBase(base, name, inP) \
    NPMake name inP requires std::derived_from<T, base>

#define npCallP(base, name, method, inP, outP) \
    npCallBase(base, name, inP) { \
        this->m_obj.method outP; \
        return *this; \
    }

#define npSetMember(base, name, member, inP, outP) \
    npCallBase(base, name, inP) { \
        if (this->m_obj) this->m_obj.member = outP; \
        return *this; \
    }

#define npWithOther(base, name, type, paramName, member) \
    npCallBase(base, name, (geode::Function<void(emerald::make::Make<type> paramName)> callback)) { \
        /* ReSharper disable once CppTemplateArgumentsCanBeDeduced */ \
        /* No, they in fact cannot be deduced. Thanks. */ \
        if (this->m_obj) callback(emerald::make::Make<type>(member)); \
        return *this; \
    }