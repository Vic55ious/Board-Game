#pragma once

#include "../BoardGame_Framework.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <vector>

struct Theme
{
    COLORREF window;
    COLORREF card;
    COLORREF border;
    COLORREF cell;
    COLORREF cellHover;
    COLORREF cellDisabled;
    COLORREF text;
    COLORREF textMuted;
    COLORREF player1;
    COLORREF player2;
    COLORREF button;
    COLORREF buttonHover;
    COLORREF accent;
};

const Theme LightTheme =
{
    RGB(248, 250, 252),
    RGB(255, 255, 255),
    RGB(203, 213, 225),
    RGB(241, 245, 249),
    RGB(226, 232, 240),
    RGB(203, 213, 225),
    RGB(15, 23, 42),
    RGB(71, 85, 105),
    RGB(30, 58, 95),
    RGB(59, 110, 140),
    RGB(37, 99, 235),
    RGB(29, 78, 216),
    RGB(45, 212, 191)
};

const Theme DarkTheme =
{
    RGB(17, 21, 28),
    RGB(25, 32, 43),
    RGB(42, 53, 70),
    RGB(33, 42, 56),
    RGB(43, 55, 73),
    RGB(21, 27, 36),
    RGB(226, 232, 240),
    RGB(148, 163, 184),
    RGB(56, 189, 248),
    RGB(245, 158, 11),
    RGB(37, 99, 235),
    RGB(29, 78, 216),
    RGB(45, 212, 191)
};
