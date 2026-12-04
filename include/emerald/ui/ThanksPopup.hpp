#pragma once

#include "PagedPopup.hpp"
#include "Styling.hpp"
#include <emerald/utils/Async.hpp>

namespace emerald::ui {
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

    /// Cache used by ThanksNode for icons.
    /// Saves icons to mod's saved value "km7dev.emerald/cached-icons".
    class IconCache {
    protected:
        std::map<int, PlayerIconInfo> m_cachedInfo;
        utils::RateLimiter m_limiter{asp::Duration::fromSecs(1)};
    public:
        std::optional<PlayerIconInfo> getIconInfo(int userId, cocos2d::CCNode* fetcher, geode::CopyableFunction<void(geode::Result<PlayerIconInfo>)> ifDelayed);
        void fetchIcon(int userId);
        void save();
        void load();

        static IconCache* get();
    };

    struct CreditButton {
        geode::ZStringView spriteName;
        std::string link;
        float relScale = 1.f;
        bool spriteIsFrame = true;
    };

    struct PlayerCredit {
        std::string username;
        int accountId;
        int userId;
        std::string whatFor;
        std::vector<CreditButton> btns;
        std::optional<PlayerIconInfo> icon;
    };

    struct ModCredit {
        std::string name;
        std::string modId;
        std::string whatFor;
        std::vector<CreditButton> btns;
    };

    /// Standard special thanks popup to use in my mods.
    class ThanksPopup : public PagedPopup {
    public:
        using Credit = std::variant<PlayerCredit, ModCredit>;
    protected:
        bool init(style::Style style, const std::vector<Credit>& credits);
    public:
        static ThanksPopup* create(style::Style style, const std::vector<Credit>& credits);
    };

    /// Node used for the special thanks popup.
    class PlayerThanksNode : public cocos2d::CCNode {
    protected:
        bool init(style::Style style, const PlayerCredit& credit);

        void loadIcon(const PlayerIconInfo& info);

        SimplePlayer* m_icon = nullptr;
        geode::LoadingSpinner* m_loading = nullptr;
    public:
        static PlayerThanksNode* create(style::Style style, const PlayerCredit& credit);
    };

    /// Node used for the special thanks popup.
    class ModThanksNode : public cocos2d::CCNode {
    protected:
        bool init(style::Style style, const ModCredit& credit);

        CCNode* m_icon = nullptr;
    public:
        static ModThanksNode* create(style::Style style, const ModCredit& credit);
    };
}

template<>
struct matjson::Serialize<emerald::ui::PlayerIconInfo> {
    static geode::Result<emerald::ui::PlayerIconInfo> fromJson(const Value &value) {
        return geode::Ok(emerald::ui::PlayerIconInfo{
            static_cast<IconType>(GEODE_UNWRAP(value["iconType"].as<int>())),
            GEODE_UNWRAP(value["iconId"].as<int>()),
            GEODE_UNWRAP(value["color1"].as<int>()),
            GEODE_UNWRAP(value["color2"].as<int>()),
            GEODE_UNWRAP(value["hasGlow"].asBool()),
            GEODE_UNWRAP(value["glow"].as<int>()),
            asp::Instant::fromRawNanos(GEODE_UNWRAP(value["expires"].asInt())),
        });
    }

    static Value toJson(emerald::ui::PlayerIconInfo style) {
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