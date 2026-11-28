//
// Created by Remus on 20/07/2025.
//

#pragma once
#include <cstdint>
#include <random>
#include "types.h"

class GameUtils
{
public:
    static bool GetNeighbourIndex(const uint32_t originIndex, const Direction& direction, const Vector2U& extents, uint32_t& outIndex)
    {
        const auto [dx, dy] = Vector2i::GetDirection(direction);
        int32_t x = static_cast<int32_t>(originIndex % extents.x) + dx;
        int32_t y = static_cast<int32_t>(originIndex / extents.x) + dy;

        if (x < 0 || x >= static_cast<int32_t>(extents.x) || y < 0 || y >= static_cast<int32_t>(extents.y))
        {
            outIndex = static_cast<uint32_t>(-1);
            return false;
        }

        outIndex = static_cast<uint32_t>(y) * extents.x + static_cast<uint32_t>(x);
        return true;
    }

    template <int32_t Distance = 1, typename Func>
    static constexpr void ForEachNeighbour(const uint32_t originIndex, const Vector2U& extents, Func&& callback)
    {
        static_assert(Distance > 0, "Distance must be greater than 0");

        const int32_t originX = static_cast<int32_t>(originIndex % extents.x);
        const int32_t originY = static_cast<int32_t>(originIndex / extents.x);
        const int32_t width   = static_cast<int32_t>(extents.x);
        const int32_t height  = static_cast<int32_t>(extents.y);

        for (int32_t dy = -Distance; dy <= Distance; ++dy)
        {
            const int32_t y = originY + dy;
            if (y < 0 || y >= height)
                continue;

            for (int32_t dx = -Distance; dx <= Distance; ++dx)
            {
                if (dx == 0 && dy == 0)
                    continue;

                const int32_t x = originX + dx;
                if (x < 0 || x >= width)
                    continue;

                callback(static_cast<uint32_t>(y * width + x));
            }
        }
    }

    static std::vector<uint32_t> GetNeighbouringCells(const uint32_t originIndex, const Vector2U& extents, const int32_t distance = 1)
    {
        std::vector<uint32_t> neighbours;

        if (distance <= 0)
            return neighbours;

        neighbours.reserve((2 * distance + 1) * (2 * distance + 1) - 1);

        const int32_t originX = static_cast<int32_t>(originIndex % extents.x);
        const int32_t originY = static_cast<int32_t>(originIndex / extents.x);
        const int32_t width   = static_cast<int32_t>(extents.x);
        const int32_t height  = static_cast<int32_t>(extents.y);

        for (int32_t dy = -distance; dy <= distance; ++dy)
        {
            const int32_t y = originY + dy;
            if (y < 0 || y >= height)
                continue;

            for (int32_t dx = -distance; dx <= distance; ++dx)
            {
                if (dx == 0 && dy == 0)
                    continue;

                const int32_t x = originX + dx;
                if (x < 0 || x >= width)
                    continue;

                neighbours.push_back(static_cast<uint32_t>(y * width + x));
            }
        }
        return neighbours;
    }
};
