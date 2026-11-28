//
// Created by Remus on 28/11/2026.
//

#pragma once
#include <array>
#include <cstdint>
#include "raylib.h"

enum class CellType : uint8_t
{
    Null        = 0,
    Wall        = 1,

    Sand        = 2,

    Water       = 3,

    Steam       = 4,
    Fire        = 5,
    Methane     = 6,
    Smoke       = 7,

};

enum class Direction : uint8_t
{
    NONE        = 0,

    UP          = 1 << 0, // 0000 0001
    DOWN        = 1 << 1, // 0000 0010
    LEFT        = 1 << 2, // 0000 0100
    RIGHT       = 1 << 3, // 0000 1000

    UP_LEFT     = 1 << 4, // 0001 0000
    UP_RIGHT    = 1 << 5, // 0010 0000
    DOWN_LEFT   = 1 << 6, // 0100 0000
    DOWN_RIGHT  = 1 << 7, // 1000 0000

    // Optional convenience masks
    ALL_CARDINALS = UP | DOWN | LEFT | RIGHT,
    ALL_DIAGONALS = UP_LEFT | UP_RIGHT | DOWN_LEFT | DOWN_RIGHT,
    ALL           = ALL_CARDINALS | ALL_DIAGONALS
};


using DirectionMask = uint32_t;

template<typename T = uint8_t, typename... V>
static constexpr T ToMask(V... flags)
{
    return (T{0} | ... | static_cast<T>(flags));
}

template<typename T = uint8_t, typename... V>
static constexpr T IndicesToMask(V... indices)
{
    return (T {0} | ... | (T{1} << static_cast<T>(indices)));
}

template<typename T = uint8_t, typename V>
static constexpr T ToFlag(V flag)
{
    return T {1} << static_cast<T>(flag);
}

template<typename T = uint8_t, typename M, typename D>
static constexpr bool MaskContains(M mask, D flag)
{
    return (static_cast<T>(mask) & static_cast<T>(flag)) != 0;
}

static constexpr std::array<std::array<Direction, 4>, 24> CARDINAL_PERMUTATIONS = {{
    {Direction::UP,    Direction::DOWN,  Direction::LEFT,  Direction::RIGHT},
    {Direction::UP,    Direction::DOWN,  Direction::RIGHT, Direction::LEFT},
    {Direction::UP,    Direction::LEFT,  Direction::DOWN,  Direction::RIGHT},
    {Direction::UP,    Direction::LEFT,  Direction::RIGHT, Direction::DOWN},
    {Direction::UP,    Direction::RIGHT, Direction::DOWN,  Direction::LEFT},
    {Direction::UP,    Direction::RIGHT, Direction::LEFT,  Direction::DOWN},

    {Direction::DOWN,  Direction::UP,    Direction::LEFT,  Direction::RIGHT},
    {Direction::DOWN,  Direction::UP,    Direction::RIGHT, Direction::LEFT},
    {Direction::DOWN,  Direction::LEFT,  Direction::UP,    Direction::RIGHT},
    {Direction::DOWN,  Direction::LEFT,  Direction::RIGHT, Direction::UP},
    {Direction::DOWN,  Direction::RIGHT, Direction::UP,    Direction::LEFT},
    {Direction::DOWN,  Direction::RIGHT, Direction::LEFT,  Direction::UP},

    {Direction::LEFT,  Direction::UP,    Direction::DOWN,  Direction::RIGHT},
    {Direction::LEFT,  Direction::UP,    Direction::RIGHT, Direction::DOWN},
    {Direction::LEFT,  Direction::DOWN,  Direction::UP,    Direction::RIGHT},
    {Direction::LEFT,  Direction::DOWN,  Direction::RIGHT, Direction::UP},
    {Direction::LEFT,  Direction::RIGHT, Direction::UP,    Direction::DOWN},
    {Direction::LEFT,  Direction::RIGHT, Direction::DOWN,  Direction::UP},

    {Direction::RIGHT, Direction::UP,    Direction::DOWN,  Direction::LEFT},
    {Direction::RIGHT, Direction::UP,    Direction::LEFT,  Direction::DOWN},
    {Direction::RIGHT, Direction::DOWN,  Direction::UP,    Direction::LEFT},
    {Direction::RIGHT, Direction::DOWN,  Direction::LEFT,  Direction::UP},
    {Direction::RIGHT, Direction::LEFT,  Direction::UP,    Direction::DOWN},
    {Direction::RIGHT, Direction::LEFT,  Direction::DOWN,  Direction::UP}
}};

static constexpr std::array<std::array<Direction, 4>, 24> DIAGONAL_PERMUTATIONS = {{
    {Direction::UP_LEFT,    Direction::UP_RIGHT,   Direction::DOWN_LEFT,  Direction::DOWN_RIGHT},
    {Direction::UP_LEFT,    Direction::UP_RIGHT,   Direction::DOWN_RIGHT, Direction::DOWN_LEFT},
    {Direction::UP_LEFT,    Direction::DOWN_LEFT,  Direction::UP_RIGHT,   Direction::DOWN_RIGHT},
    {Direction::UP_LEFT,    Direction::DOWN_LEFT,  Direction::DOWN_RIGHT, Direction::UP_RIGHT},
    {Direction::UP_LEFT,    Direction::DOWN_RIGHT, Direction::UP_RIGHT,   Direction::DOWN_LEFT},
    {Direction::UP_LEFT,    Direction::DOWN_RIGHT, Direction::DOWN_LEFT,  Direction::UP_RIGHT},

    {Direction::UP_RIGHT,   Direction::UP_LEFT,    Direction::DOWN_LEFT,  Direction::DOWN_RIGHT},
    {Direction::UP_RIGHT,   Direction::UP_LEFT,    Direction::DOWN_RIGHT, Direction::DOWN_LEFT},
    {Direction::UP_RIGHT,   Direction::DOWN_LEFT,  Direction::UP_LEFT,    Direction::DOWN_RIGHT},
    {Direction::UP_RIGHT,   Direction::DOWN_LEFT,  Direction::DOWN_RIGHT, Direction::UP_LEFT},
    {Direction::UP_RIGHT,   Direction::DOWN_RIGHT, Direction::UP_LEFT,    Direction::DOWN_LEFT},
    {Direction::UP_RIGHT,   Direction::DOWN_RIGHT, Direction::DOWN_LEFT,  Direction::UP_LEFT},

    {Direction::DOWN_LEFT,  Direction::UP_LEFT,    Direction::UP_RIGHT,   Direction::DOWN_RIGHT},
    {Direction::DOWN_LEFT,  Direction::UP_LEFT,    Direction::DOWN_RIGHT, Direction::UP_RIGHT},
    {Direction::DOWN_LEFT,  Direction::UP_RIGHT,   Direction::UP_LEFT,    Direction::DOWN_RIGHT},
    {Direction::DOWN_LEFT,  Direction::UP_RIGHT,   Direction::DOWN_RIGHT, Direction::UP_LEFT},
    {Direction::DOWN_LEFT,  Direction::DOWN_RIGHT, Direction::UP_LEFT,    Direction::UP_RIGHT},
    {Direction::DOWN_LEFT,  Direction::DOWN_RIGHT, Direction::UP_RIGHT,   Direction::UP_LEFT},

    {Direction::DOWN_RIGHT, Direction::UP_LEFT,    Direction::UP_RIGHT,   Direction::DOWN_LEFT},
    {Direction::DOWN_RIGHT, Direction::UP_LEFT,    Direction::DOWN_LEFT,  Direction::UP_RIGHT},
    {Direction::DOWN_RIGHT, Direction::UP_RIGHT,   Direction::UP_LEFT,    Direction::DOWN_LEFT},
    {Direction::DOWN_RIGHT, Direction::UP_RIGHT,   Direction::DOWN_LEFT,  Direction::UP_LEFT},
    {Direction::DOWN_RIGHT, Direction::DOWN_LEFT,  Direction::UP_LEFT,    Direction::UP_RIGHT},
    {Direction::DOWN_RIGHT, Direction::DOWN_LEFT,  Direction::UP_RIGHT,   Direction::UP_LEFT}
}};

inline uint32_t FastRand(uint32_t& state)
{
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

inline bool OneInN(uint32_t& state, uint32_t n)
{
    return FastRand(state) < (UINT32_MAX / n);
}

template<typename T>
struct Vector2T
{
    T x, y;
};

struct Vector2U : Vector2T<uint32_t>
{
};

struct Vector2i : Vector2T<int32_t>
{
    static constexpr Vector2i GetDirection(const Direction& direction)
    {
        switch (direction)
        {
            case Direction::UP: return Vector2i {0, -1};
            case Direction::DOWN: return Vector2i {0,1};
            case Direction::LEFT: return Vector2i {-1,0};
            case Direction::RIGHT: return Vector2i{1,0};
            case Direction::UP_LEFT: return Vector2i{-1, -1};
            case Direction::UP_RIGHT: return Vector2i {1,-1};
            case Direction::DOWN_LEFT: return Vector2i {-1,1};
            case Direction::DOWN_RIGHT: return Vector2i {1,1};
            default: return Vector2i{0, 0}; // fallback
        }
    }
};

static constexpr uint8_t Lerp16(uint8_t a, uint8_t b, uint16_t t)
{
    const uint32_t t65536 = static_cast<uint32_t>(t) + (t >> 15);
    const int32_t diff = static_cast<int32_t>(b) - static_cast<int32_t>(a);
    return static_cast<uint8_t>(a + ((diff * static_cast<int32_t>(t65536)) >> 16));
}

static constexpr Color Lerp(Color a, Color b, uint16_t t)
{
    return Color{
        Lerp16(a.r, b.r, t),
        Lerp16(a.g, b.g, t),
        Lerp16(a.b, b.b, t),
        Lerp16(a.a, b.a, t)
    };
}

