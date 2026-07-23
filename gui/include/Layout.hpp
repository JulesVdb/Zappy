/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Layout.hpp
*/

#pragma once

class Layout {
    public:
        static constexpr float SIDE_PANEL_MIN_W = 180.f;
        static constexpr float SIDE_PANEL_MAX_W = 320.f;

        static constexpr const char *FONT_PATH = "gui/assets/font.ttf";
        static constexpr const char *HEAL_PATH = "gui/assets/heal.png";
        static constexpr const char *POTION_PATH = "gui/assets/potion.png";
        static constexpr const char *SWORD_PATH = "gui/assets/sword.png";
        static constexpr const char *PICKAXE_PATH = "gui/assets/pickaxe.png";
        static constexpr const char *PICKAXE_VAMPIRE_PATH = "gui/assets/pickaxe_vampire.png";
        static constexpr const char *BOTRK_PATH = "gui/assets/botrk.png";
        static constexpr const char *INFINITY_SWORD_PATH = "gui/assets/infinity_sword.png";
        static constexpr const char *VICTORY_PATH = "gui/assets/victory.png";
        static constexpr const char *EGG_PATH = "gui/assets/eggs.png";

        static float sidePanelWidth(float windowWidth)
        {
            const float ideal = windowWidth * 0.22f;

            if (ideal < SIDE_PANEL_MIN_W)
                return SIDE_PANEL_MIN_W;
            if (ideal > SIDE_PANEL_MAX_W)
                return SIDE_PANEL_MAX_W;
            return ideal;
        }

        static float panelX(float windowWidth)
        {
            return windowWidth - sidePanelWidth(windowWidth);
        }

        static float mapWidth(float windowWidth)
        {
            return windowWidth - sidePanelWidth(windowWidth);
        }
};
