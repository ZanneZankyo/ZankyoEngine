#pragma once

#include "Types.h"

#include <span>
#include <ranges>
#include <cstdint>
#include <vector>

template <std::ranges::contiguous_range R>
constexpr uint32_t ByteSize(const R& range) noexcept
{
    return static_cast<uint32_t>(std::span{range}.size_bytes());
}

template <typename T>
void MemSet(std::vector<T>& vector, const T& val)
{
    std::fill(vector.begin(), vector.end(), val);
}

template <typename T>
void MemZero(std::vector<T>& vector)
{
    MemSet(vector, 0);
}