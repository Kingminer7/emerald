#pragma once

#include <Geode/cocos/base_nodes/CCNode.h>

#include <utility>

namespace emerald::utils::search {
    struct Query {
        virtual ~Query() = default;

        virtual bool indexed() {
            return false;
        }
        virtual geode::Result<cocos2d::CCNode*, bool> search(cocos2d::CCNode* parent, int indexOffset) = 0;
        virtual const char* getName() = 0;
    };

    #define CASt_IF_NOT_CCNODE(thingy) \
        if (auto res = thingy) { \
            if constexpr (!std::is_same_v<cocos2d::CCNode, T>) { \
                if (auto casted = geode::cast::typeinfo_cast<T*>(thingy)) { \
                    return geode::Ok(casted); \
                } \
                return geode::Err(true); \
            } \
            return geode::Ok(res); \
        } \
        return geode::Err(false);

    template <class T>
    struct IdQuery : Query {
        IdQuery(std::string id) : id(std::forward<std::string>(id)) {}
        std::string id;

        const char* getName() override {
            return "IdQuery";
        }

        geode::Result<cocos2d::CCNode*, bool> search(cocos2d::CCNode* parent, int offset) override {
            CASt_IF_NOT_CCNODE(parent->getChildByID(id))
        }
    };

    template <class T>
    struct IdRecQuery : Query {
        IdRecQuery(std::string id) : id(std::forward<std::string>(id)) {}
        std::string id;

        const char* getName() override {
            return "IdRecQuery";
        }

        geode::Result<cocos2d::CCNode*, bool> search(cocos2d::CCNode* parent, int offset) override {
            CASt_IF_NOT_CCNODE(parent->getChildByIDRecursive(id))
        }
    };

    template <class T>
    struct IndexQuery : Query {
        IndexQuery(int index) : index(std::forward<int>(index)) {}
        int index;

        const char* getName() override {
            return "IndexQuery";
        }

        bool indexed() override {
            return true;
        }

        geode::Result<cocos2d::CCNode*, bool> search(cocos2d::CCNode* parent, int offset) override {
            offset = index >= 0 ? offset : -offset; 
            CASt_IF_NOT_CCNODE(parent->getChildByIndex(index + offset))
        }
    };

    template <class T>
    struct TagQuery : Query {
        TagQuery(int index) : tag(std::forward<int>(index)) {}
        int tag;

        const char* getName() override {
            return "TagQuery";
        }

        geode::Result<cocos2d::CCNode*, bool> search(cocos2d::CCNode* parent, int offset) override {
            CASt_IF_NOT_CCNODE(parent->getChildByTag(tag))
        }
    };

    template <class T>
    struct TypeQuery : Query {
        TypeQuery(int index) : index(index) {}
        int index;

        const char* getName() override {
            return "TypeQuery";
        }

        bool indexed() override {
            return true;
        }

        geode::Result<cocos2d::CCNode*, bool> search(cocos2d::CCNode* parent, int offset) override {
            offset = index >= 0 ? offset : -offset;
            auto res = parent->getChildByType<T>(index + offset);
            if (res) return geode::Ok(res);
            return geode::Err(false);
        }
    };

    template <class T>
    struct SpriteQuery : Query {
        SpriteQuery(const char* name, int index) : name(name), index(index) {}
        const char* name;
        int index;

        const char* getName() override {
            return "SpriteQuery";
        }

        bool indexed() override {
            return true;
        }

        geode::Result<cocos2d::CCNode*, bool> search(cocos2d::CCNode* parent, int offset) override {
            offset = index >= 0 ? offset : -offset;
            CASt_IF_NOT_CCNODE(geode::cocos::getChildBySpriteName(parent, name, index + offset))
        }
    };

    template <class T>
    struct SpriteFrameQuery : Query {
        SpriteFrameQuery(const char* name, int index) : name(name), index(index) {}
        const char* name;
        int index;

        const char* getName() override {
            return "SpriteFrameQuery";
        }

        bool indexed() override {
            return true;
        }

        geode::Result<cocos2d::CCNode*, bool> search(cocos2d::CCNode* parent, int offset) override {
            offset = index >= 0 ? offset : -offset;
            CASt_IF_NOT_CCNODE(geode::cocos::getChildBySpriteFrameName(parent, name, index + offset))
        }
    };

    #define BUILDER(name, clazz, typedParams, params) \
        template <class T = cocos2d::CCNode> \
        NodeSearch& name typedParams { \
            m_queries.push_back(std::make_unique<clazz<T>>params); \
            return *this; \
        }

    /// basically just nodequery but it loops instead. don't forget .search(node)!
    /// technically also reusable since the node isnt passed thru ctor here
    class NodeSearch {
        std::vector<std::unique_ptr<Query>> m_queries;
    public:
        BUILDER(id, IdQuery, (std::string id), (std::move(id)))
        BUILDER(idRec, IdRecQuery, (std::string id), (std::move(id)))
        BUILDER(index, IndexQuery, (int index), (index))
        BUILDER(tag, TagQuery, (int tag), (tag))
        BUILDER(sprite, SpriteQuery, (const char* name, int index = 0), (name, index))
        BUILDER(spriteFrame, SpriteFrameQuery, (const char* name, int index = 0), (name, index))

        template <class T> // not using macro just so it doesn't do the default thing here
        NodeSearch& type(int index = 0) {
            m_queries.push_back(std::make_unique<TypeQuery<T>>(index));
            return *this;
        }

    private:
        cocos2d::CCNode* find(size_t index, cocos2d::CCNode* parent) {
            // i like seeing the thingies in console
            #ifdef EMERALD_sillyloggingthings
            #define logspacething(fmtstr, ...) geode::log::info("{}" fmtstr, spaces, __VA_ARGS__)
            std::string spaces = "";
            int i = 0;
            while (i < index) {
                spaces += "  ";
                i++;
            }
            #else
            #define logspacething(...)
            #endif

            auto& query = m_queries[index];
            int offset = 0;

            logspacething("Starting at index {} (node {}).", index, parent->getID());

            while (true) {
                auto res = query->search(parent, offset);
                if (res) {
                    logspacething("Index {} found ({}).", index, query->getName());
                    if (index + 1 >= m_queries.size()) {
                        logspacething("End of chain.", index, query->getName());
                        return res.unwrap();
                    }
                    if (auto next = find(index + 1, res.unwrap())) {
                        return next;
                    }

                    if (!query->indexed()) {
                        logspacething("{} is not indexed, moving up.", query->getName());
                        return nullptr;
                    }
                    logspacething("{} is indexed, moving to next offset.", query->getName());
                    offset++;
                    continue;
                }

                logspacething("Did not find node with query {} {}.", query->getName(), offset);

                if (!query->indexed() || !res.unwrapErr()) {
                    logspacething("{} is not indexed or returned bad ignoring cast, moving up.", query->getName());
                    return nullptr;
                }
                offset++;
            }
        }
    public:

        cocos2d::CCNode* search(cocos2d::CCNode* parent) {
            if (m_queries.empty()) return nullptr;
            #ifdef EMERALD_sillyloggingthings
            geode::log::info("Starting search.");
            #endif
            return find(0, parent);
        }
    };

    #undef BUILDER
    #undef CASt_IF_NOT_CCNODE
}
