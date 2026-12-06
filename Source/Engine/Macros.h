#pragma once

#include <type_traits>

template<typename Enum>
struct EnableBitMaskOperators : std::false_type {};

template<typename Enum>
constexpr bool EnableBitMaskOperators_v = EnableBitMaskOperators<Enum>::value;

template<typename Enum>
constexpr Enum operator|(Enum lhs, Enum rhs) noexcept requires (EnableBitMaskOperators_v<Enum>)
{
    using Underlying = std::underlying_type_t<Enum>;
    return static_cast<Enum>(static_cast<Underlying>(lhs) | static_cast<Underlying>(rhs));
}

template<typename Enum>
constexpr Enum operator&(Enum lhs, Enum rhs) noexcept requires (EnableBitMaskOperators_v<Enum>)
{
    using Underlying = std::underlying_type_t<Enum>;
    return static_cast<Enum>(static_cast<Underlying>(lhs) & static_cast<Underlying>(rhs));
}

template<typename Enum>
constexpr Enum operator^(Enum lhs, Enum rhs) noexcept requires (EnableBitMaskOperators_v<Enum>)
{
    using Underlying = std::underlying_type_t<Enum>;
    return static_cast<Enum>(static_cast<Underlying>(lhs) ^ static_cast<Underlying>(rhs));
}

template<typename Enum>
constexpr Enum operator~(Enum rhs) noexcept requires (EnableBitMaskOperators_v<Enum>)
{
    using Underlying = std::underlying_type_t<Enum>;
    return static_cast<Enum>(~static_cast<Underlying>(rhs));
}

template<typename Enum>
constexpr Enum& operator|=(Enum& lhs, Enum rhs) noexcept requires (EnableBitMaskOperators_v<Enum>) 
{ return lhs = lhs | rhs; }

template<typename Enum>
constexpr Enum& operator&=(Enum& lhs, Enum rhs) noexcept requires (EnableBitMaskOperators_v<Enum>) 
{ return lhs = lhs & rhs; }

template<typename Enum>
constexpr Enum& operator^=(Enum& lhs, Enum rhs) noexcept requires (EnableBitMaskOperators_v<Enum>) 
{ return lhs = lhs ^ rhs; }

template<typename Enum>
constexpr bool HasAnyFlags(Enum flags, Enum contains) noexcept requires (EnableBitMaskOperators_v<Enum>)
{
    using Underlying = std::underlying_type_t<Enum>;
    return (static_cast<Underlying>(flags) & static_cast<Underlying>(contains)) != 0;
}

template<typename Enum>
constexpr bool HasAllFlags(Enum flags, Enum contains) noexcept requires (EnableBitMaskOperators_v<Enum>)
{
    using Underlying = std::underlying_type_t<Enum>;
    return (static_cast<Underlying>(flags) & static_cast<Underlying>(contains)) == static_cast<Underlying>(contains);
}

#define MAKE_ENUM_FLAGS(EnumType) \
    template<> struct EnableBitMaskOperators<EnumType> : std::true_type {};
