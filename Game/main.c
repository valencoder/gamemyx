#include "engine.h"
#include "Data/data.h"
#include "level.h"

void GameMain()
{
    /* load common data: sprites, palettes, etc. into memory */
    GAME_LoadData();

    /* load first game level */
    GAME_LoadLevel(&map_New_Year_Home_tmx);

    for (;;) {
        GAME_RunLevel();
    }
}