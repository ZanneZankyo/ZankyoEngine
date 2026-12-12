#pragma once

#include "Types.h"

#include <array>
#include <cassert>
#include <type_traits>
#include <vector>

// TODO: no time to waste, just use std::vector and write utils for now
class Array
{
    
};

class ArrayUtils
{
public:
    template <typename Type>
    static void RemoveAndSwap(std::vector<Type>& array, size_t removeAtIndex);
    
    template <typename Type>
    static void RemoveAndSwap(std::vector<Type>& array, typename std::vector<Type>::iterator it);
};

template <typename Type>
void ArrayUtils::RemoveAndSwap(std::vector<Type>& array, size_t removeAtIndex)
{
    assert(removeAtIndex < array.size() && "Index out of bounds!");
    if (removeAtIndex < array.size() - 1) 
    {
        array[removeAtIndex] = std::move(array.back());
    }
    array.pop_back();
}

template <typename Type>
void ArrayUtils::RemoveAndSwap(std::vector<Type>& array, typename std::vector<Type>::iterator it)
{
    assert(array.begin() <= it && it < array.end() && "Index out of bounds!");
    if (it != array.end() - 1) 
    {
        *it = std::move(array.back());
    }
    array.pop_back();
}


template <typename EnumType, typename ValueType, size_t Size = sizeof(EnumType) * 256>
struct EnumArray
{
    static_assert(std::is_enum_v<EnumType>, "EnumType must be an enum");
    static_assert(sizeof(EnumType) <= sizeof(uint16), "EnumType is too large");

    std::array<ValueType, Size> Data{};

    constexpr ValueType& operator[](EnumType Key) noexcept
    {
        return Data[static_cast<std::underlying_type_t<EnumType>>(Key)];
    }

    constexpr const ValueType& operator[](EnumType Key) const noexcept
    {
        return Data[static_cast<std::underlying_type_t<EnumType>>(Key)];
    }
    
    constexpr ValueType& operator[](uint32 Key) noexcept
    {
        assert(Key < sizeof(EnumType) * 256);
        return Data[static_cast<std::underlying_type_t<EnumType>>(Key)];
    }

    constexpr const ValueType& operator[](uint32 Key) const noexcept
    {
        assert(Key < sizeof(EnumType) * 256);
        return Data[static_cast<std::underlying_type_t<EnumType>>(Key)];
    }
};
