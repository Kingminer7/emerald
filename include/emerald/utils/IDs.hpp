#pragma once

#define EMERALD_MOD_ID_THING "km7dev.emerald"

// Borrowed from Geode and altered for my use case

#define addModIdOperator(modid, internalName, op) \
namespace emerald::internal { \
    template <size_t N> \
    struct StringConcat##internalName##Slash { \
        static constexpr size_t extra = sizeof(modid); \
        char buffer[extra + N]{}; \
        constexpr StringConcat##internalName##Slash(const char (&pp)[N]) { \
            char id[] = modid; \
            for (int i = 0; i < sizeof(id); ++i) { \
                buffer[i] = id[i]; \
            } \
            buffer[extra - 1] = '/'; \
            for (int i = 0; i < N; ++i) { \
                buffer[extra + i] = pp[i]; \
            } \
        } \
    }; \
} \
 \
template <emerald::internal::StringConcat##internalName##Slash Str> \
constexpr auto operator""##op() { \
    return Str.buffer; \
}

addModIdOperator("geode.loader", Geode, _gode)
addModIdOperator(EMERALD_MOD_ID_THING, Emerald, _emrld)
