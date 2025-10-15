//
// Created by nck on 10/11/25.
//
#pragma once
#include <cstdint>

namespace rng {
    inline constexpr std::uint32_t A = 1664525u;
    inline constexpr std::uint32_t C = 1013904223u;
    inline constexpr std::uint64_t M = 0x1'0000'0000ULL; // 2^32
}