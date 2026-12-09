/*
 * Copyright (c) 2021 DrunkFly Team
 * Licensed under 3-clause BSD license
 */
#include "engine_p.h"
#if ENABLE_COLLISION

#ifdef __SDCC
#pragma codeseg MYX_COLLISIONS
#pragma constseg MYX_COLLISIONS
#endif

bool MYX_CollidesWithMap16x16(int x, int y)
{
    int left = x + 3;
    int top = y + 3;
    int right = left + 10 - 1;
    int bottom = top + 10 - 1;

    if (left < 0 || top < 0)
        return true;

    byte tileLeft = (byte)(left >> 3);
    byte tileTop = (byte)(top >> 3);
    byte tileRight = (byte)(right >> 3);
    byte tileBottom = (byte)(bottom >> 3);

    for (byte ty = tileTop; ty <= tileBottom; ++ty) {
        for (byte tx = tileLeft; tx <= tileRight; ++tx) {
            if (MYX_IsSmallTileBlocking(tx, ty))
                return true;
        }
    }

    return false;
}

#endif
