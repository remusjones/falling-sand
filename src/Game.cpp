//
// Created by Remus on 19/07/2025.
//

#include "Game.h"
#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"
#include "systems/FallingSandsSystem.h"

Game::Game() : gridTexture(), shader()
{
    windowSettings.windowWidth = 800;
    windowSettings.windowHeight = 450;
    windowSettings.windowTitle = "falling-sand";

    Setup();
    Update();
    Shutdown();
}

void Game::Setup()
{
    InitWindow(windowSettings.windowWidth, windowSettings.windowHeight, windowSettings.windowTitle.c_str());

    rlImGuiSetup(true);

    systemManager = std::make_unique<SystemManager>();

    int32_t worldSizeX = windowSettings.windowWidth * 1;
    int32_t worldSizeY = (windowSettings.windowHeight * 1) - reservedUIHeight;

    cellPixels = std::vector<Color>(worldSizeX * worldSizeY);

    Image image = {
        .data = cellPixels.data(),
        .width = worldSizeX,
        .height = worldSizeY,
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };

    gridTexture = LoadTextureFromImage(image);
    shader = LoadShader(NULL, "resources/shaders/fallingSand_fs.glsl");
    fallingSandsSystem = systemManager->RegisterSystem<FallingSandsSystem>("falling sands", Vector2U { static_cast<uint32_t>(worldSizeX), static_cast<uint32_t>(worldSizeY) });

    systemManager->Init();
}

void Game::DrawUI()
{
    ImGui::SetNextWindowPos(ImVec2(0, static_cast<float>(windowSettings.windowHeight) - 80), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSettings.windowWidth), 80), ImGuiCond_Always);

    ImGui::Begin("Palette", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar);

    ImGui::Text("Select Cell Type:");

    auto DrawSelectableButton = [&](const char* label, CellType type)
    {
        bool isSelected = (selectedCellType == type);

        if (isSelected)
        {
            ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.4f, 0.7f, 1.0f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.5f, 0.8f, 1.0f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.3f, 0.6f, 0.9f, 1.0f));
        }

        if (ImGui::Button(label))
        {
            selectedCellType = type;
        }

        if (isSelected)
        {
            ImGui::PopStyleColor(3);
        }

        ImGui::SameLine();
    };

    if (ImGui::Button("Reset"))
    {
        fallingSandsSystem->Reset();
    }

    ImGui::SameLine();
    ImGui::SliderInt("size", &drawSize, 1, 100);

    DrawSelectableButton("Wall",    CellType::Wall);
    DrawSelectableButton("Sand",    CellType::Sand);
    DrawSelectableButton("Water",   CellType::Water);
    DrawSelectableButton("Fire",    CellType::Fire);
    DrawSelectableButton("Steam",   CellType::Steam);
    DrawSelectableButton("Methane", CellType::Methane);
    DrawSelectableButton("Smoke", CellType::Smoke);


    ImGui::NewLine();
    ImGui::End();
}
void Game::Update()
{
    constexpr float c_fixed_time = 60.0f;
    constexpr float c_fixed_delta_time = 1.0f / c_fixed_time;
    constexpr float c_max_frame_time = 0.25f;
    float accumulator = 0.0f;

    while (!WindowShouldClose())
    {
        float frameTime = std::min(GetFrameTime(), c_max_frame_time);
        accumulator += frameTime;

        const Vector2 mousePos = GetMousePosition();
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            float cellWidth = static_cast<float>(windowSettings.windowWidth) / static_cast<float>(fallingSandsSystem->GetWidth());
            float cellHeight = static_cast<float>(windowSettings.windowHeight - reservedUIHeight) / static_cast<float>(fallingSandsSystem->GetHeight());

            int cellX = static_cast<int>(mousePos.x / cellWidth);
            int cellY = static_cast<int>(mousePos.y / cellHeight);

            if (cellX >= 0 && cellX < fallingSandsSystem->GetWidth() && cellY >= 0 && cellY < fallingSandsSystem->GetHeight())
            {
                const Vector2U extents{ fallingSandsSystem->GetWidth(), fallingSandsSystem->GetHeight() };
                const uint32_t index = cellY * extents.x + cellX;

                for (uint32_t idx : GameUtils::GetNeighbouringCells(index, extents, drawSize))
                {
                    fallingSandsSystem->ModifyCell(idx, selectedCellType);
                }
                fallingSandsSystem->ModifyCell(index, selectedCellType);
            }
        }
        while (accumulator >= c_fixed_delta_time)
        {
            systemManager->Update(c_fixed_delta_time);
            accumulator -= c_fixed_delta_time;
        }

        BeginDrawing();
        rlImGuiBegin();

        ClearBackground(RAYWHITE);

        DrawSim();
        DrawUI();

        rlImGuiEnd();
        EndDrawing();
    }
    UnloadTexture(gridTexture);
}

void Game::Shutdown()
{
    systemManager->Shutdown();
    rlImGuiShutdown();
    CloseWindow();
}

void Game::DrawSim()
{
    BeginShaderMode(shader);

    const uint32_t width = fallingSandsSystem->GetWidth();
    const uint32_t height = fallingSandsSystem->GetHeight();
    std::vector<Cell>& grid = fallingSandsSystem->GetGrid();

    if (cellPixels.size() != width * height)
    {
        cellPixels.resize(width * height);
    }

    for (int i = 0; i < width * height; ++i)
    {
        cellPixels[i] = GetCellTypeColor(grid[i]);
    }

    UpdateTexture(gridTexture, cellPixels.data());

    float resolution[2] = { static_cast<float>(width), static_cast<float>(height) };
    SetShaderValue(shader, GetShaderLocation(shader, "resolution"), resolution, SHADER_UNIFORM_VEC2);
    SetShaderValueTexture(shader, GetShaderLocation(shader, "cellTex"), gridTexture);

    Rectangle src = { 0, 0, static_cast<float>(width), static_cast<float>(height) };
    Rectangle dst = {
        0,
        0,
        static_cast<float>(GetScreenWidth()),
        static_cast<float>(GetScreenHeight() - reservedUIHeight)
    };
    DrawTexturePro(gridTexture, src, dst, { 0, 0 }, 0.0f, WHITE);

    EndShaderMode();
}
