#include <emerald/Prelude.hpp>
#include <emerald/make/Make.hpp>
#include <emerald/nodes/ThanksPopup.hpp>

using namespace geode::prelude;
using namespace emerald::prelude;

struct IconGetEvent : Event<IconGetEvent, bool(int accId, PlayerIconInfo& var, IconCache* caller)> {
    using Event::Event;
};

struct IconFetchedEvent : Event<IconFetchedEvent, void(Result<PlayerIconInfo>), int> {
    using Event::Event;
};

IconCache* IconCache::get() {
    static auto instance = new IconCache;
    IconGetEvent().listen([](int accId, PlayerIconInfo& var, IconCache* caller) {
        if (caller == instance) return false;
        if (auto found = instance->m_cachedInfo.find(accId); found != instance->m_cachedInfo.end()) {
            var = found->second;
            return true;
        }
        return false;
    }).leak();
    return instance;
}

std::optional<PlayerIconInfo> IconCache::getIconInfo(int userId, CCNode* fetcher, CopyableFunction<void(Result<PlayerIconInfo>)> ifDelayed) {
    if (auto found = m_cachedInfo.find(userId); found != m_cachedInfo.end()) return found->second;
    PlayerIconInfo info;
    if (IconGetEvent().send(userId, info, this)) {
        return info;
    }
    fetcher->addEventListener("km7dev.emerald/icon-cache-listener", IconFetchedEvent(userId), std::move(ifDelayed));
    fetchIcon(userId);
    return std::nullopt;
}

void IconCache::fetchIcon(int userId) {
    async::spawn([this, userId] -> arc::Future<> {
        co_await m_limiter.wait();

        auto req = web::WebRequest()
            .userAgent("")
            .header("Content-Type", "application/x-www-form-urlencoded")
            .bodyString(fmt::format("secret=Wmfd2893gb7&str={}", userId));
        auto res = co_await req.post("https://www.boomlings.com/database/getGJUsers20.php");
        if (!res.ok()) {
            queueInMainThread([userId] {
                IconFetchedEvent(userId).send(Err("Failed to fetch icon."));
            });
            co_return;
        }
        auto sres = res.string();
        if (!sres) {
            queueInMainThread([userId] {
                IconFetchedEvent(userId).send(Err("Failed to get response as string."));
            });
            co_return;
        }
        auto split = string::split(sres.unwrap(), ":");
        if (split.size() % 2 == 1) {
            queueInMainThread([userId] {
                IconFetchedEvent(userId).send(Err("Response had odd number of entries."));
            });
            co_return;
        }

        #define parseInt(var, error) \
            auto nres = numFromString<int>(value); \
            if (!nres) { \
                queueInMainThread([userId] { \
                    IconFetchedEvent(userId).send(Err(error)); \
                }); \
                co_return; \
            } \
            var = nres.unwrap();

        PlayerIconInfo info{
            .expires = asp::Instant::now().saturatingAdd(asp::Duration::fromWeeks(2)),
        };
        for (size_t i = 0; i < split.size(); i += 2) {
            const auto& key = split[i];
            const auto& value = split[i + 1];

            int* target = nullptr;
            const char* error = nullptr;

            if (key == "9") {
                parseInt(info.iconId, "Failed to parse icon id to integer.");
            } else if (key == "10") {
                parseInt(info.color1, "Failed to parse color 1 to integer.");
            } else if (key == "11") {
                parseInt(info.color2, "Failed to parse color 2 to integer.");
            } else if (key == "14") {
                parseInt(auto var, "Failed to parse icon type to integer.")
                info.iconType = static_cast<IconType>(var);
            } else if (key == "15") {
                info.hasGlow = value == "2";
            } else if (key == "51") {
                parseInt(info.glow, "Failed to parse glow color to integer.");
            }

            if (target) {
                auto nres = numFromString<int>(value);
                if (!nres) {
                    IconFetchedEvent(userId).send(Err(error));
                    co_return;
                }
                *target = nres.unwrap();
            }
        }
        co_await async::waitForMainThread<void>([userId, info, this] {
            IconFetchedEvent(userId).send(Ok(info));
            m_cachedInfo[userId] = info;
        });
        #undef parseInt
        co_return;
    });
    // auto ptr = std::make_shared<PlayerIconInfo>(PlayerIconInfo{
    //     .iconType = score->m_iconType,
    //     .iconId = score->m_iconID,
    //     .color1 = score->m_color1,
    //     .color2 = score->m_color2,
    //     .hasGlow = score->m_glowEnabled,
    //     .glow = score->m_color3,
    //     .expires =
    // });
    // IconFetchedEvent(score->m_accountID).send(Ok(ptr));
    // m_cachedInfo[score->m_accountID] = std::move(ptr);
}

void IconCache::save() {
    if (m_cachedInfo.empty()) {
        Mod::get()->getSaveContainer().erase("km7dev.emerald/cached-icons");
        return;
    }
    auto val = matjson::Value();
    for (auto [id, info] : m_cachedInfo) {
         val.set(fmt::to_string(id), matjson::Value(info));
    }
    Mod::get()->setSavedValue("km7dev.emerald/cached-icons", val);
}

void IconCache::load() {
    for (auto [id, val] : Mod::get()->getSavedValue("km7dev.emerald/cached-icons", matjson::Value{})) {
        auto nres = numFromString<int>(id);
        if (!nres) {
            log::error("(Emerald) Failed to load icon with key {}: {}", id, nres.unwrapErr());
            continue;
        }
        auto ires = val.as<PlayerIconInfo>();
        if (!ires) {
            log::error("(Emerald) Failed to load icon with key {}: {}", id, ires.unwrapErr());
            continue;
        }
        auto info = ires.unwrap();
        if (info.expires.durationSince(asp::Instant::now()).isZero()) continue;
        m_cachedInfo[nres.unwrap()] = info;
    }
}

bool ThanksPopup::init(Style style, const std::vector<Credit>& credits) {
    if (!PagedPopup::init(ceil(credits.size() / 5.f), 380.f, 260.f, getBackgroundSprite(style))) return false;
    m_noElasticity = true;
    addExtraBackground(m_mainLayer, style);
    if (style == Geode) {
        setTitle("Special Thanks!", "bigFont.fnt", .525f, 16.5f);
    } else {
        setTitle("Special Thanks!", "goldFont.fnt", .7f, 16.f);
    }
    m_pageContainer->setZOrder(1);
    m_mainLayer->getLayout<CopySizeLayout>()->remove(m_pageContainer);

    Make(m_leftBtn).withDisplayNodeCast<CCSprite>([style](auto spr) {
        spr.frameName(style == Geode ? "GJ_arrow_02_001.png" : "GJ_arrow_01_001.png");
    });

    Make(m_rightBtn).withDisplayNodeCast<CCSprite>([style](auto spr) {
        spr.frameName(style == Geode ? "GJ_arrow_02_001.png" : "GJ_arrow_01_001.png");
    });

    Make<NineSlice>::create("square02_small.png")
        .size(360.f, 220.f)
        .id("credits-bg")
        .opacity(75)
        .parentAtPos(m_mainLayer, Anchor::Center, {0.f, -10.f});

    Make(m_pageContainer)
        .size(360.f, 220.f)
        .posAnchored(Anchor::Center, {0.f, -10.f})
        .updateLayout();

    for (int p = 0; p < m_pages.size(); p++) {
        auto page = getPage(p);
        for (int i = 0; i < 5; i++) {
            if (credits.size() <= p * 5 + i) break;
            auto credit = credits[p * 5 + i];
            if (std::holds_alternative<PlayerCredit>(credit)) {
                Make<PlayerThanksNode>::create(style, std::get<PlayerCredit>(credit))
                    .parent(page);
            } else {
                Make<ModThanksNode>::create(style, std::get<ModCredit>(credit))
                    .parent(page);
            }
        }
        page->setLayout(Make<SimpleAxisLayout>::create(Axis::Column)
            .scaling(AxisScaling::None)
            .align(MainAxisAlignment::Center)
            .gap(5.f));
    }

    return true;
}

ThanksPopup* ThanksPopup::create(Style style, const std::vector<Credit>& credits) {
    auto ret = new ThanksPopup();
    if (!ret->init(style, credits)) {
        delete ret;
        return nullptr;
    }
    ret->autorelease();
    return ret;
}

bool PlayerThanksNode::init(Style style, const PlayerCredit& credit) {
    if (!CCNode::init()) return false;

    setAnchorPoint({.5f, .5f});
    setContentSize({360.f, 40.f});

    Make<NineSlice>::create("square02_small.png")
        .size(getContentSize())
        .id("background")
        .opacity(75)
        .parentAtPos(this, Anchor::Center);

    Button* btn;
    Make<Button>::createLabel(credit.username, "goldFont.fnt", [credit](auto) {
        ProfilePage::create(credit.accountId, false)->show();
    })
        .id("name-label")
        .scale(.75f)
        .scaleMult(1.1f)
        .store(btn)
        .parentAtPos(this, Anchor::Left, {45.f + btn->getScaledContentWidth() / 2, 10.f});

    Make<Label>::create(credit.whatFor, "chatFont.fnt")
        .id("what-label")
        .anchor(0.f, .5f)
        .scale(.7f)
        .parentAtPos(this, Anchor::Left, {45.f, -7.f});

    auto btnCont = Make<CCNode>::create()
        .id("button-row")
        .anchor(1.f, .5f)
        .width(120.f)
        .scale(.75f)
        .parentAtPos(this, Anchor::Right, {-5.f, 0.f});

    for (auto& [sprite, link, scale, frame] : credit.btns) {
        if (frame) {
            Make<Button>::createFrameName(sprite, [link](auto) {
                web::openLinkInBrowser(link);
            }).parent(btnCont)
                .scale(scale)
                .layoutOpts(AxisLayoutOptions::create()->setRelativeScale(scale));
        } else {
            Make<Button>::createFileName(sprite, [link](auto) {
                web::openLinkInBrowser(link);
            }).parent(btnCont)
                .scale(scale)
                .layoutOpts(AxisLayoutOptions::create()->setRelativeScale(scale));
        }
    }

    btnCont.layout(Make<RowLayout>::create()
        .align(AxisAlignment::End)
        .gap(3.f));

    if (credit.icon) {
        loadIcon(*credit.icon);
    } else {
        if (auto res = IconCache::get()->getIconInfo(credit.userId, this, [this](auto res) {
            if (res) loadIcon(res.unwrap());
            else {
                static PlayerIconInfo failedInfo{};
                loadIcon(failedInfo);
            }
        })) {
            loadIcon(res.value());
        } else {
            m_loading = Make<LoadingSpinner>::create(32.f)
                .id("loading-circle")
                .parentAtPos(this, Anchor::Left, {20.f, 0.f});;
        }
    }

    return true;
}

void PlayerThanksNode::loadIcon(const PlayerIconInfo& info) {
    if (m_loading) m_loading->removeFromParent();
    Make<SimplePlayer>::create(0)
        .updateFrame(info.iconId, info.iconType)
        .colors(GameManager::get()->colorForIdx(info.color1), GameManager::get()->colorForIdx(info.color2))
        .onlyIf(info.hasGlow, [info](auto self) {
            self.glowOutline(GameManager::get()->colorForIdx(info.glow));
        })
        .scale(.9f)
        .store(m_icon);

    runAction(CallFuncExt::create([this] {
        m_icon->updateColors();
    }));

    Make<Button>::createNode(m_icon, [info](auto) {
        ItemInfoPopup::create(info.iconId, GameManager::get()->iconTypeToUnlockType(info.iconType))->show();
    })
        .id("player-icon")
        .size(32.f, 32.f)
        .parentAtPos(this, Anchor::Left, {20.f, 0.f});
    m_icon->setPosition(CCPoint{16.f, 16.f});
}

PlayerThanksNode* PlayerThanksNode::create(Style style, const PlayerCredit& credit) {
    auto ret = new PlayerThanksNode();
    if (!ret->init(style, credit)) {
        delete ret;
        return nullptr;
    }
    ret->autorelease();
    return ret;
}

bool ModThanksNode::init(Style style, const ModCredit& credit) {
    if (!CCNode::init()) return false;

    setAnchorPoint({.5f, .5f});
    setContentSize({360.f, 40.f});

    Make<NineSlice>::create("square02_small.png")
        .size(getContentSize())
        .id("background")
        .opacity(75)
        .parentAtPos(this, Anchor::Center);

    Button* btn;
    Make<Button>::createLabel(credit.name, "goldFont.fnt", [credit](auto) {
        openInfoPopup(credit.modId);
    })
        .id("mod-name")
        .scale(.75f)
        .scaleMult(1.1f)
        .store(btn)
        .parentAtPos(this, Anchor::Left, {45.f + btn->getScaledContentWidth() / 2, 10.f});

    Make<Label>::create(credit.whatFor, "chatFont.fnt")
        .id("what-label")
        .anchor(0.f, .5f)
        .scale(.7f)
        .parentAtPos(this, Anchor::Left, {45.f, -7.f});

    auto btnCont = Make<CCNode>::create()
        .id("button-row")
        .anchor(1.f, .5f)
        .width(120.f)
        .scale(.75f)
        .parentAtPos(this, Anchor::Right, {-5.f, 0.f});

    for (auto& [sprite, link, scale, frame] : credit.btns) {
        if (frame) {
            Make<Button>::createFrameName(sprite, [link](auto) {
                web::openLinkInBrowser(link);
            }).parent(btnCont)
                .scale(scale)
                .layoutOpts(AxisLayoutOptions::create()->setRelativeScale(scale));
        } else {
            Make<Button>::createFileName(sprite, [link](auto) {
                web::openLinkInBrowser(link);
            }).parent(btnCont)
                .scale(scale)
                .layoutOpts(AxisLayoutOptions::create()->setRelativeScale(scale));
        }
    }

    btnCont.layout(Make<RowLayout>::create()
        .align(AxisAlignment::End)
        .gap(3.f));

    if (Loader::get()->getInstalledMod(credit.modId)) {
        m_icon = createModLogo(credit.modId);
    } else {
        m_icon = createServerModLogo(credit.modId);
    }

    Make(m_icon)
        .id("mod-logo")
        .scale(.68f)
        .parentAtPos(this, Anchor::Left, {20.f, 0.f});

    return true;
}

ModThanksNode* ModThanksNode::create(Style style, const ModCredit& credit) {
    auto ret = new ModThanksNode();
    if (!ret->init(style, credit)) {
        delete ret;
        return nullptr;
    }
    ret->autorelease();
    return ret;
}

$on_mod(DataSaved) {
    IconCache::get()->save();
}

$on_mod(Loaded) {
    IconCache::get()->load();
}