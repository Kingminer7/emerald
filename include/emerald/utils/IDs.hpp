#pragma once

#define EMERALD_MOD_ID_THING "km7dev.emerald"
#include <Geode/utils/string.hpp>

namespace emerald::internal {
    template <geode::utils::string::ConstexprString ModId, geode::utils::string::ConstexprString Str>
    consteval auto ConcatIdSlash() {
        return geode::utils::string::ConstexprString<>::toLiteral([] {
            geode::utils::string::ConstexprString<> str;
            str.push(std::string_view{ModId.data(), ModId.size()});
            str.push('/');
            str.push(std::string_view{Str.data(), Str.size()});
            return str;
        });
    }
}

template <geode::utils::string::ConstexprString Str>
constexpr auto operator""_gode() {
    return emerald::internal::ConcatIdSlash<"geode.loader", Str>();
}

template <geode::utils::string::ConstexprString Str>
constexpr auto operator""_emrld() {
    return emerald::internal::ConcatIdSlash<EMERALD_MOD_ID_THING, Str>();
}
