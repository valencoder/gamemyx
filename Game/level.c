#include "level.h"
#include "character.h"
#include "player.h"
#include "Data/data.h"
#include "Data/HeartBitmaps.h"

#define MAX_COGS 4

static Character enemies[MAX_ENEMIES];
static byte enemyCount;
static byte npcX[MAX_NPCS];
static byte npcY[MAX_NPCS];
static byte npcCount;
static byte cogPresent[MAX_COGS];
static byte cogX[MAX_COGS];
static byte cogY[MAX_COGS];
static byte cogCount;
static byte exitToForest;
static byte exitToHome;
static byte levelWon;
static byte touchedNpc;
static const MapInfo* currentMap;

static void DrawHearts(void)
{
    const byte* img = Heart0;
    if (playerCurLives >= 4) img = Heart4;
    else if (playerCurLives == 3) img = Heart3;
    else if (playerCurLives == 2) img = Heart2;
    else if (playerCurLives == 1) img = Heart1;
    MYX_DrawLayer2Bitmap(2, 2, img, HEART0_BANK);
}

static void OnPlayerCollision(byte tag)
{
    if (tag >= TAG_COG && tag < TAG_COG + MAX_COGS) {
        byte i = (byte)(tag - TAG_COG);
        if (i < cogCount && cogPresent[i]) {
            MYX_FillLayer2Rect(cogX[i], cogY[i], 16, 16, MYX_TRANSPARENT_COLOR_INDEX8);
            cogPresent[i] = 0;
            if (playerCurLives < 4)
                playerCurLives++;
        }
        return;
    }

    if (tag >= TAG_NPC && tag < TAG_NPC + MAX_NPCS) {
        touchedNpc = (byte)(tag - TAG_NPC + 1);
        return;
    }

    if (tag >= TAG_ENEMY && tag < TAG_ENEMY + MAX_ENEMIES) {
        GAME_DamagePlayer(1);
        return;
    }
}

void MapObjectHandler(const MapObject* obj)
{
    switch (obj->func) {
        case FUNC_NPC1:
        case FUNC_NPC2:
            if (npcCount < MAX_NPCS) {
                npcX[npcCount] = (byte)obj->x;
                npcY[npcCount] = (byte)obj->y;
                npcCount++;
            }
            break;

        case FUNC_ITEM1:
            if (cogCount < MAX_COGS) {
                cogPresent[cogCount] = 1;
                cogX[cogCount] = (byte)obj->x;
                cogY[cogCount] = (byte)obj->y;
                cogCount++;
            }
            break;

        case FUNC_ENEMY1:
            if (enemyCount < MAX_ENEMIES) {
                Character_Init(&enemies[enemyCount], obj->x, obj->y, (byte)(TAG_ENEMY + enemyCount), SwordsmanData);
                enemies[enemyCount].direction = obj->dir;
                enemyCount++;
            }
            break;

        default:
            break;
    }
}

static void LoadLevelInternal(const MapInfo* map)
{
    enemyCount = 0;
    npcCount = 0;
    cogCount = 0;
    exitToForest = 0;
    exitToHome = 0;
    levelWon = 0;
    touchedNpc = 0;
    currentMap = map;

    MYX_ResetQuests();
    MYX_DestroyAllAnimSprites();
    MYX_DestroyAllSprites();
    MYX_ClearInventory();
    MYX_ResetHUD();
    MYX_SetCollisionCallback(TAG_PLAYER, OnPlayerCollision);
    MYX_RegisterHUD(DrawHearts);
    MYX_ClearLayer2(MYX_TRANSPARENT_COLOR_INDEX8);

    if (map == &map_New_Year_Home_tmx)
        MYX_LoadTileset(InsideTileset, INSIDETILESET_BANK);
    else
        MYX_LoadTileset(ForestTileset, FORESTTILESET_BANK);

    MYX_LoadMap(map, &MapObjectHandler);

    if (cogCount == 0 && map == &map_New_Year_Forest_tmx) {
        cogPresent[0]=1; cogX[0]=200; cogY[0]=72;  cogCount++;
    }

    {
        int px = MYX_PlayerX * MYX_TILE_WIDTH;
        int py = MYX_PlayerY * MYX_TILE_HEIGHT;
        GAME_InitPlayer(px, py);

        /* test enemy near player for easy verification */
        if (enemyCount == 0) {
            int ex = px + 48;
            int ey = py;
            if (ex > MYX_MapWidth - 20) ex = px - 48;
            if (ex < 0) ex = 8;
            Character_Init(&enemies[enemyCount], ex, ey, (byte)(TAG_ENEMY + enemyCount), SwordsmanData);
            enemies[enemyCount].direction = DIR_LEFT;
            enemyCount++;
        }
    }
}

void GAME_LoadLevel(const MapInfo* map)
{
    LoadLevelInternal(map);
}

static void DrawLevelObjects(void)
{
    byte i;
    /* clear only HUD/pickup area to avoid ghosting without full-screen erase */
    MYX_FillLayer2Rect(0, 0, 40, 24, MYX_TRANSPARENT_COLOR_INDEX8);
    for (i = 0; i < cogCount; i++) {
        if (cogPresent[i])
            MYX_FillLayer2Rect(cogX[i], cogY[i], 16, 16, MYX_TRANSPARENT_COLOR_INDEX8);
    }
    MYX_DrawHUD();
    for (i = 0; i < cogCount; i++) {
        if (cogPresent[i]) {
            MYX_DrawLayer2Bitmap(cogX[i], cogY[i], Heart1, HEART1_BANK);
            MYX_AddCollision(cogX[i], cogY[i], 16, 16, (byte)(TAG_COG + i));
        }
    }

    for (i = 0; i < npcCount; i++) {
        MYX_AddCollision(npcX[i], npcY[i], 16, 16, (byte)(TAG_NPC + i));
    }

    for (i = 0; i < enemyCount; i++) {
        Character_Draw(&enemies[i]);
        Character_ForwardBackwardMove(&enemies[i]);
    }
}

static void CheckExits(void)
{
    if (currentMap == &map_New_Year_Home_tmx) {
        if (player.y > MYX_MapHeight - 24)
            exitToForest = 1;
    } else {
        if (player.x < 8 && player.y < 40)
            exitToHome = 1;
    }
}

static void HandleNpcTouch(void)
{
    byte i;
    if (touchedNpc == 0)
        return;
    i = (byte)(touchedNpc - 1);
    touchedNpc = 0;
    if (i >= npcCount)
        return;

    if (currentMap == &map_New_Year_Home_tmx) {
        MYX_DrawDialogBubble(npcX[i], npcY[i], 16,
            "Happy New Year!\nTake gifts in forest.");
    } else {
        if (playerCurLives >= 4) {
            MYX_DrawDialogBubble(npcX[i], npcY[i], 16,
                "You found all gifts!\nYou win!");
            levelWon = 1;
        } else {
            MYX_DrawDialogBubble(npcX[i], npcY[i], 16,
                "Find hearts in forest.\nThen come back.");
        }
    }
    MYX_ClearLayer2(MYX_TRANSPARENT_COLOR_INDEX8);
    MYX_WaitKeyReleased();
}

void GAME_RunLevel(void)
{
    for (;;) {
        LoadLevelInternal(currentMap ? currentMap : &map_New_Year_Home_tmx);
        while (GAME_IsPlayerAlive() && !exitToForest && !exitToHome && !levelWon) {
            MYX_BeginFrame();
            GAME_UpdatePlayer();
            DrawLevelObjects();
            MYX_EndFrame();
            HandleNpcTouch();
            CheckExits();
        }

        if (!GAME_IsPlayerAlive()) {
            MYX_DisplayNotification("You Died!");
            currentMap = &map_New_Year_Home_tmx;
            continue;
        }
        if (levelWon) {
            MYX_DisplayNotification("You saved New Year!");
            currentMap = &map_New_Year_Home_tmx;
            continue;
        }
        if (exitToForest) {
            currentMap = &map_New_Year_Forest_tmx;
            continue;
        }
        if (exitToHome) {
            currentMap = &map_New_Year_Home_tmx;
            continue;
        }
    }
}