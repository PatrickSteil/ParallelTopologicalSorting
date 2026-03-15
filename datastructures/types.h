#pragma once

#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <vector>

using Vertex = std::uint32_t;
using Time = std::uint32_t;
using Weight = std::uint32_t;
using Index = std::size_t;
using Distance = std::uint8_t;
using CellId = std::uint16_t;

constexpr Vertex noVertex = static_cast<Vertex>(-1);
constexpr Time noTime = static_cast<Time>(-1);
constexpr Weight noWeight = std::numeric_limits<Weight>::max();
constexpr Index noIndex = static_cast<Index>(-1);
constexpr Distance noDistance = std::numeric_limits<Distance>::max();
constexpr Distance infinity = std::numeric_limits<Distance>::max() / 2;
constexpr CellId noCellId = std::numeric_limits<CellId>::max();

enum Direction : bool { FWD, BWD };
