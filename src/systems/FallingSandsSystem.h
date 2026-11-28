//
// Created by Remus on 19/07/2025.
//

#pragma once
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "src/GameUtils.h"
#include "System.h"
#include "src/Cell.h"


class FallingSandsSystem : public System
{
public:
    FallingSandsSystem(const std::string_view& name, const Vector2U& inGridSize);

    void Init() override;

    void WakeCell(uint32_t index);

    void Update(const float& deltaTime) override;
    void Shutdown() override;

    void Reset();
    void ModifyCell(uint32_t cellIndex, CellType cellType);

    std::vector<Cell>& GetGrid() { return grid; }

    [[nodiscard]] uint32_t GetWidth() const { return gridSize.x; }
    [[nodiscard]] uint32_t GetHeight() const { return gridSize.y; }
private:

    std::vector<Cell> grid;
    Vector2U gridSize;

    std::mt19937 fastRng;
    bool simClockBit : 1 = false;

    std::vector<uint32_t> activeCells;
    std::vector<uint32_t> newActiveCellsIndices;
    std::vector<uint32_t> nextActiveCells;
    std::vector<uint32_t> queuedGeneration;
    uint32_t currentGeneration = 0;
    std::array<std::array<Direction, 8>, 128> precomputedDirections;
    uint32_t rngState = 123456789u;
};
