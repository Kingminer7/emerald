#pragma once

#include <asp/sync/Mutex.hpp>
#include <arc/time/Sleep.hpp>

#include "PagedPopup.hpp"
#include "Styling.hpp"

namespace emerald::nodes {
    /// Data stored by icon cache.
    struct PlayerIconInfo {
        IconType iconType;
        int iconId;
        int color1;
        int color2;
        bool hasGlow;
        int glow;
        asp::Instant expires;
    };

    // Thank you dank
    /// Async rate limiter used by icon cache.
    struct RateLimiter {
        asp::Duration interval;
        asp::Mutex<asp::Instant> nextPermit {asp::Instant::now() };

        auto wait() {
            asp::Instant deadline;
            auto now = asp::Instant::now();

            {
                auto guard = nextPermit.lock();
                deadline = std::max(now, *guard);
                *guard = deadline + interval;
            }

            return arc::sleepUntil(deadline);
        }
    };

    /// Cache used by ThanksNode for icons.
    /// Saves icons to mod's saved value "km7dev.emerald/cached-icons".
    class IconCache {
    protected:
        std::map<int, PlayerIconInfo> m_cachedInfo;
        RateLimiter m_limiter{asp::Duration::fromSecs(1)};
    public:
        std::optional<PlayerIconInfo> getIconInfo(int userId, cocos2d::CCNode* fetcher, geode::CopyableFunction<void(geode::Result<PlayerIconInfo>)> ifDelayed);
        void fetchIcon(int userId);
        void save();
        void load();

        static IconCache* get();
    };

    struct PlayerCredit {
        struct Button {
            geode::ZStringView spriteName;
            std::string link;
            float relScale = 1.f;
            bool spriteIsFrame = true;
        };

        std::string username;
        int accountId;
        int userId;
        std::string whatFor;
        std::vector<Button> btns;
        std::optional<PlayerIconInfo> icon;
    };

    /// Standard special thanks popup to use in my mods.
    class ThanksPopup : public PagedPopup {
    protected:
        bool init(style::Style style, const std::vector<PlayerCredit>& credits);
    public:
        static ThanksPopup* create(style::Style style, const std::vector<PlayerCredit>& credits);
    };

    /// Node used for the special thanks popup.
    class ThanksNode : public cocos2d::CCNode {
    protected:
        bool init(style::Style style, const PlayerCredit& credit);

        void loadIcon(const PlayerIconInfo& info);

        SimplePlayer* m_icon = nullptr;
        geode::LoadingSpinner* m_loading = nullptr;
    public:
        static ThanksNode* create(style::Style style, const PlayerCredit& credit);
    };
}

template<>
struct matjson::Serialize<emerald::nodes::PlayerIconInfo> {
    static geode::Result<emerald::nodes::PlayerIconInfo> fromJson(const Value &value) {
        return geode::Ok(emerald::nodes::PlayerIconInfo{
            static_cast<IconType>(GEODE_UNWRAP(value["iconType"].as<int>())),
            GEODE_UNWRAP(value["iconId"].as<int>()),
            GEODE_UNWRAP(value["color1"].as<int>()),
            GEODE_UNWRAP(value["color2"].as<int>()),
            GEODE_UNWRAP(value["hasGlow"].asBool()),
            GEODE_UNWRAP(value["glow"].as<int>()),
            asp::Instant::fromRawNanos(GEODE_UNWRAP(value["expires"].asInt())),
        });
    }

    static Value toJson(emerald::nodes::PlayerIconInfo style) {
        return makeObject({
            {"iconType", static_cast<int>(style.iconType)},
            {"iconId", style.iconId},
            {"color1", style.color1},
            {"color2", style.color2},
            {"hasGlow", style.hasGlow},
            {"glow", style.glow},
            {"expires", style.expires.rawNanos()}
        });
    }
};