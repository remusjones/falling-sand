//
// Created by Remus on 19/07/2025.
//
#include "FallingSandsSystem.h"
#include <algorithm>
#include <memory>
#include <random>

FallingSandsSystem::FallingSandsSystem(const std::string_view& name, const Vector2U& inGridSize) : System(name)
{
    gridSize = inGridSize;
    grid = std::vector<Cell>(gridSize.y * gridSize.x);
}

void FallingSandsSystem::Init()
{
    std::mt19937 rng(std::random_device{}());
    rngState = rng();

    const size_t totalCells = gridSize.x * gridSize.y;
    activeCells.reserve(totalCells);
    nextActiveCells.reserve(totalCells);
    queuedGeneration.assign(totalCells, 0);

    for (auto& dirArray : precomputedDirections)
    {
        const auto& cardinals = CARDINAL_PERMUTATIONS[rng() % 24];
        const auto& diagonals = DIAGONAL_PERMUTATIONS[rng() % 24];

        if (rng() & 1)
        {
            std::ranges::copy(cardinals, dirArray.begin());
            std::ranges::copy(diagonals, dirArray.begin() + 4);
        }
        else
        {
            std::ranges::copy(diagonals, dirArray.begin());
            std::ranges::copy(cardinals, dirArray.begin() + 4);
        }
    }
}

void FallingSandsSystem::WakeCell(const uint32_t index)
{
    if (queuedGeneration[index] != currentGeneration)
    {
        queuedGeneration[index] = currentGeneration;
        nextActiveCells.push_back(index);
    }
}

void FallingSandsSystem::Update(const float& deltaTime)
{
    std::ranges::shuffle(activeCells, fastRng);
    nextActiveCells.clear();
    currentGeneration++;
    simClockBit = !simClockBit;

    for (const uint32_t& index : activeCells)
    {
        Cell& cell = grid[index];

        if (cell.NeedsTick())
        {
            cell.Tick(rngState);
            WakeCell(index);
        }

        if (cell.lastUpdatedSimClock == simClockBit)
        {
            continue;
        }

        DirectionMask cellMovement = cell.GetMovementMask();

        if (static_cast<uint8_t>(cellMovement) != 0)
        {
            const auto& directions = precomputedDirections[FastRand(rngState) & 127];
            for (Direction currentDirection : directions)
            {
                if (!MaskContains(cellMovement, currentDirection))
                    continue;

                uint32_t neighborIdx;
                if (GameUtils::GetNeighbourIndex(index, currentDirection, gridSize, neighborIdx))
                {
                    Cell& cellFrom = grid[index];
                    Cell& cellTo   = grid[neighborIdx];

                    if (CanDisplace(cellFrom.cellType, cellTo.cellType))
                    {
                        cellFrom.Mix(cellTo);
                        cellFrom.lastUpdatedSimClock = simClockBit;
                        std::swap(cellFrom, cellTo);

                        WakeCell(neighborIdx);
                        GameUtils::ForEachNeighbour<2>(neighborIdx, gridSize, [&](uint32_t wakeIdx)
                        {
                            WakeCell(wakeIdx);
                        });

                        break;
                    }
                }
            }
        }


    }

    std::swap(activeCells, nextActiveCells);
}

void FallingSandsSystem::Shutdown()
{
}

void FallingSandsSystem::Reset()
{
    grid = std::vector<Cell>(GetWidth() * GetHeight());
}

void FallingSandsSystem::ModifyCell(const uint32_t cellIndex, const CellType cellType)
{
    Cell& cell = grid[cellIndex];
    cell.Reset(cellType);
    cell.lastUpdatedSimClock = simClockBit;
    activeCells.push_back(cellIndex);
}
