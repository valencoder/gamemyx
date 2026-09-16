/*
 * Copyright (c) 2021 DrunkFly Team
 * Licensed under 3-clause BSD license
 */
#include "importer.h"

#define CHECK_ARG \
    if (i == argc - 1) { \
        fprintf(stderr, "error: missing command line argument after \"%s\".\n", argv[i]); \
        return 1; \
    }

static void printUsage()
{
    printf(
        "GameMYX asset importer.\n"
        "Usage: Importer [options]\n"
        "\n"
        "Options:\n"
        "  -outpath <dir>     output directory for generated files\n"
        "  -startbank <n>     first bank to place data into\n"
        "  -loadimage <file>  load an image (PNG/BMP/JPG/...)\n"
        "  -area8x8 <x> <y>   sprite area of 8x8 tiles at (x,y)\n"
        "  -area16x16 <x> <y> sprite area of 16x16 tiles at (x,y)\n"
        "  -area <x> <y> <w> <h>  sprite area in pixels\n"
        "  -histogram         build color histogram of current image\n"
        "  -transparent <rgb> set transparent color (hex, e.g. 0xFF00FF)\n"
        "  -palette4          build 4-bit image palette\n"
        "  -outpalette4 <file>  write 4-bit palette\n"
        "  -outsprite4 <file>  write 4-bit sprite\n"
        "  -outsprite8 <file>  write 8-bit sprite\n"
        "  -outbitmap <file>  write 8-bit bitmap\n"
        "  -loadtsx <file>    load a Tileset XML\n"
        "  -loadtmx <file>    load a TMX map\n"
        "  -outmaps <file>    write tilemap list header\n"
        "  -outtiles4 <file>  write 4-bit tileset\n"
        "  -loadfnt <file>    load a BMFont file\n"
        "  -outfontlist <file>  write font list header\n"
        "  -outsymlist <file> write banked symbols header\n"
        "  -loadpt3 <file> <symbol>  load a PT3 music module\n"
        "  -help, -h          show this help\n");
}

int main(int argc, char** argv)
{
    if (argc == 1) {
        printUsage();
        return 1;
    }

    atexit(unloadImage);
    atexit(unloadTilesets);
    atexit(unloadTilemap);
    atexit(unloadOutputs);

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-help") || !strcmp(argv[i], "-h")) {
            printUsage();
            return 0;
        } else if (!strcmp(argv[i], "-outpath")) {
            CHECK_ARG
            strcpy(outputPath, argv[++i]);
        } else if (!strcmp(argv[i], "-startbank")) {
            CHECK_ARG
            currentBank = atoi(argv[++i]);
            currentBankSize = 0;
        } else if (!strcmp(argv[i], "-loadimage")) {
            CHECK_ARG
            loadImage(argv[++i]);
        } else if (!strcmp(argv[i], "-area8x8")) {
            CHECK_ARG
            int x = atoi(argv[++i]);
            CHECK_ARG
            int y = atoi(argv[++i]);
            imageAreaX = x * 8;
            imageAreaY = y * 8;
            imageAreaW = 8;
            imageAreaH = 8;
        } else if (!strcmp(argv[i], "-area16x16")) {
            CHECK_ARG
            int x = atoi(argv[++i]);
            CHECK_ARG
            int y = atoi(argv[++i]);
            imageAreaX = x * 16;
            imageAreaY = y * 16;
            imageAreaW = 16;
            imageAreaH = 16;
        } else if (!strcmp(argv[i], "-area")) {
            CHECK_ARG
            imageAreaX = atoi(argv[++i]);
            CHECK_ARG
            imageAreaY = atoi(argv[++i]);
            CHECK_ARG
            imageAreaW = atoi(argv[++i]);
            CHECK_ARG
            imageAreaH = atoi(argv[++i]);
        } else if (!strcmp(argv[i], "-histogram")) {
            buildImageHistogram();
        } else if (!strcmp(argv[i], "-transparent")) {
            CHECK_ARG
            setTransparentColor(strtol(argv[++i], NULL, 0));
        } else if (!strcmp(argv[i], "-palette4")) {
            makeImagePalette4();
        } else if (!strcmp(argv[i], "-outpalette4")) {
            CHECK_ARG
            outputImagePalette4(argv[++i]);
        } else if (!strcmp(argv[i], "-outsprite4")) {
            CHECK_ARG
            output4BitSprite(argv[++i]);
        } else if (!strcmp(argv[i], "-outsprite8")) {
            CHECK_ARG
            output8BitSprite(argv[++i]);
        } else if (!strcmp(argv[i], "-outbitmap")) {
            CHECK_ARG
            output8BitBitmap(argv[++i]);
        } else if (!strcmp(argv[i], "-loadtsx")) {
            CHECK_ARG
            loadTileset(argv[++i]);
        } else if (!strcmp(argv[i], "-loadtmx")) {
            CHECK_ARG
            loadTilemap(argv[++i]);
        } else if (!strcmp(argv[i], "-outmaps")) {
            CHECK_ARG
            outputTilemapList(argv[++i]);
        } else if (!strcmp(argv[i], "-outtiles4")) {
            CHECK_ARG
            outputTileset4Bit(argv[++i]);
        } else if (!strcmp(argv[i], "-loadfnt")) {
            CHECK_ARG
            loadFnt(argv[++i]);
        } else if (!strcmp(argv[i], "-outfontlist")) {
            CHECK_ARG
            outputFontList(argv[++i]);
        } else if (!strcmp(argv[i], "-outsymlist")) {
            CHECK_ARG
            writeSymbolList(argv[++i]);
        } else if (!strcmp(argv[i], "-loadpt3")) {
            CHECK_ARG
            const char* file = argv[++i];
            CHECK_ARG
            loadPT3(file, argv[++i]);
        } else {
            fprintf(stderr, "error: unknown command line argument \"%s\".\n", argv[i]);
            return 1;
        }
    }

    writeOutputFiles();
    return 0;
}
