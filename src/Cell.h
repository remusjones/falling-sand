//
// Created by Remus on 28/11/2026.
//

#pragma once
#include "types.h"

constexpr uint16_t GetCellLifetimeDefault(CellType cellType)
{
    switch (cellType)
    {
        case CellType::Steam:   return 120;
        case CellType::Fire:    return 10;
        case CellType::Smoke:   return 50;
        default:                return 0;
    }
}

static constexpr bool CanDisplace(CellType from, const CellType to)
{
    constexpr uint8_t DisplacementMask[] = {
        /* Null  */     0,
        /* Wall  */     0,
        /* Sand  */     IndicesToMask<uint8_t>(CellType::Null, CellType::Water),
        /* Water */     IndicesToMask<uint8_t>(CellType::Null, CellType::Fire),
        /* Steam  */    IndicesToMask<uint8_t>(CellType::Null, CellType::Water),
        /* Fire */      IndicesToMask<uint8_t>(CellType::Null, CellType::Steam, CellType::Water, CellType::Methane),
        /* Methane */   IndicesToMask<uint8_t>(CellType::Null, CellType::Water, CellType::Fire),
        /* Smoke */     IndicesToMask<uint8_t>(CellType::Null, CellType::Water, CellType::Fire, CellType::Steam),
    };

    const uint8_t targetBit = uint8_t{1} << static_cast<uint8_t>(to);
    return (DisplacementMask[static_cast<uint8_t>(from)] & targetBit) != 0;
}

struct Cell
{
    CellType cellType = CellType::Null;
    bool lastUpdatedSimClock : 1 = false;
    uint16_t lifetime = 0;

    void Reset(const CellType overrideAs)
    {
        cellType = overrideAs;
        lifetime = GetCellLifetimeDefault(cellType);
    }

    [[nodiscard]] DirectionMask GetMovementMask() const
    {
        switch (cellType)
        {
            case CellType::Sand:
                return ToMask<DirectionMask>(
                    Direction::DOWN, Direction::DOWN_LEFT, Direction::DOWN_RIGHT
                );

            case CellType::Water:
                return ToMask<DirectionMask>(
                    Direction::DOWN, Direction::DOWN_LEFT, Direction::DOWN_RIGHT,
                    Direction::LEFT, Direction::RIGHT
                );

            case CellType::Steam:
            case CellType::Fire:
            case CellType::Methane:
            case CellType::Smoke:
                return ToMask<DirectionMask>(
                    Direction::UP, Direction::UP_LEFT, Direction::UP_RIGHT,
                    Direction::LEFT, Direction::RIGHT
                );

            case CellType::Null:
            case CellType::Wall:
            default:
                return 0;
        }
    }

    [[nodiscard]] bool NeedsTick() const
    {
        switch (cellType)
        {
            case CellType::Steam:
            case CellType::Fire:
            case CellType::Methane:
            case CellType::Smoke:
                return lifetime > 0;

            default:
                return false;
        }
    }

    void Tick(uint32_t randState)
    {
        switch (cellType)
        {
            case CellType::Fire:
            {
                if (lifetime > 0 && --lifetime == 0)
                {
                    if (OneInN(randState, 5))
                    {
                        Reset(CellType::Smoke);
                    }
                    else
                    {
                        Reset(CellType::Null);
                    }
                }
                break;
            }

            case CellType::Steam:
            case CellType::Methane:
            case CellType::Smoke:
            {
                if (lifetime > 0 && --lifetime == 0)
                {
                    Reset(CellType::Null);
                }
                break;
            }

            default:
                break;
        }
    }

    void Mix(Cell& other)
    {
        switch (cellType)
        {
            case CellType::Water:
            {
                switch (other.cellType)
                {
                    case CellType::Fire:
                        Reset(CellType::Steam);
                        break;
                    default:
                        break;
                }
                break;
            }

            case CellType::Methane:
            {
                switch (other.cellType)
                {
                    case CellType::Fire:
                        Reset(CellType::Fire);
                        break;
                    default:
                        break;
                }
                break;
            }

            default:
                break;
        }
    }
};


static Color GetCellTypeColor(const Cell& cell)
{
    switch (cell.cellType)
    {
        case CellType::Wall:
        {
            return CLITERAL(Color){ .r = 55, .g = 55, .b = 55, .a = 255 };
        }
        case CellType::Sand:
        {
            return BEIGE;
        }
        case CellType::Water:
        {
            return CLITERAL(Color){ .r = 111, .g = 122, .b = 252, .a = 255 };
        }
        case CellType::Steam:
        {
            return CLITERAL(Color){ .r = 0, .g = 0, .b = 55, .a = 255 };
        }
        case CellType::Fire:
        {
            return Lerp({.r = 255,.g = 154, .b = 0, .a = 255}, {.r = 255,.g = 0, .b = 0, .a = 255}, static_cast<uint16_t>(static_cast<uint32_t>(cell.lifetime) * 65535u / GetCellLifetimeDefault(cell.cellType)));
        }
        case CellType::Methane:
        {
            return CLITERAL(Color){ .r = 0, .g = 55, .b = 55, .a = 255 };
        }
        case CellType::Smoke:
        {
            return Lerp(BROWN,DARKBROWN, static_cast<uint32_t>(cell.lifetime) * 65535u / GetCellLifetimeDefault(cell.cellType));
        }
        default: return BLACK;
    }
}
