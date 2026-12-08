#pragma once

#include "Types.h"

#include <span>
#include <ranges>
#include <cstdint>

template <std::ranges::contiguous_range R>
constexpr uint32_t ByteSize(const R& range) noexcept
{
    return static_cast<uint32_t>(std::span{range}.size_bytes());
}