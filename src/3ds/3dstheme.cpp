#include "3dstheme.h"

// L'ordre doit rester identique à la liste "optionsForTheme" du menu.
static const STheme themes[THEME_COUNT] =
{
    {   // 0 - Classique (couleurs d'origine, Material bleu sur fond blanc)
        "Classic",
        0x1976D2, 0xFFFFFF, 0x90CAF9, 0xFFFFFF, 0xFFFFFF,
        0xFFFFFF, 0x333333, 0xFFFFFF, 0x777777, 0x000000,
        0x333333, 0x777777, 0x888888, 0x1E88E5, 0x1E88E5
    },
    {   // 1 - Nuit (gris très sombre, accent bleu clair)
        "Night",
        0x1F1F1F, 0xE0E0E0, 0x7A7A7A, 0x82B1FF, 0xE0E0E0,
        0x121212, 0x2E2E2E, 0xFFFFFF, 0xB0B0B0, 0xFFFFFF,
        0xCFCFCF, 0x8A8A8A, 0x6B6B6B, 0x82B1FF, 0x82B1FF
    },
    {   // 2 - Solarized sombre
        "Solarized Dark",
        0x073642, 0x93A1A1, 0x586E75, 0xB58900, 0x93A1A1,
        0x002B36, 0x586E75, 0xFDF6E3, 0xEEE8D5, 0xFDF6E3,
        0x839496, 0x586E75, 0x586E75, 0xB58900, 0x2AA198
    },
    {   // 3 - Solarized clair
        "Solarized Light",
        0xEEE8D5, 0x586E75, 0x93A1A1, 0x268BD2, 0x586E75,
        0xFDF6E3, 0x268BD2, 0xFDF6E3, 0xEEE8D5, 0x002B36,
        0x657B83, 0x93A1A1, 0x93A1A1, 0xCB4B16, 0x2AA198
    },
    {   // 4 - Material sombre (bleu-gris et turquoise)
        "Material Dark",
        0x00695C, 0xFFFFFF, 0xB2DFDB, 0xFFFFFF, 0xFFFFFF,
        0x263238, 0x00796B, 0xFFFFFF, 0xB2DFDB, 0xFFFFFF,
        0xECEFF1, 0x90A4AE, 0x607D8B, 0x4DB6AC, 0x4DB6AC
    }
};

static int currentTheme = 0;

void theme3dsSet(int index)
{
    if (index < 0 || index >= THEME_COUNT)
        index = 0;
    currentTheme = index;
}

int theme3dsGetIndex()
{
    return currentTheme;
}

const STheme *theme3dsGet()
{
    return &themes[currentTheme];
}
