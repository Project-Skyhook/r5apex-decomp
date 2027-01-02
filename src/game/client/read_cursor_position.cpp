#include "tier0/platform.h"

namespace
{
struct InputSystem
{
    struct Methods
    {
        void* reserved[15];
        bool (*ShouldSkipCursorRead)(InputSystem*, void*);
        }* methods;
};
struct CursorInput
{
    struct Methods
    {
        void* reserved[36];
        void (*ReadCursor)(CursorInput*, int*, int*);
        }* methods;
};
struct Surface
{
    struct Methods
    {
        void* reserved[53];
        void (*GetWindowSize)(Surface*, int*, int*);
    }* methods;
};

struct Engine
{
    struct Methods
    {
        void* reserved[16];
        void (*GetScreenSize)(Engine*, int*, int*);
        int (*GetScreenYOffset)(Engine*);
    }* methods;
};

struct Input
{
    byte reserved[0xe48];
    void* mouseDevice;
};

extern "C" CursorInput* g_CursorInput_14D40B380;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Engine* g_Engine_14D415040;
extern "C" InputSystem* g_InputSystem_14D40B350;
}

// @decomp va=0x140706e20 symbol=ReadClientCursorPosition status=cleaned name=ReadClientCursorPosition subsys=client_entities
extern "C" DECOMP_NOINLINE void ReadClientCursorPosition(Input* input, int* x, int* y, int* unclampedX, int* unclampedY)
{
    if (g_InputSystem_14D40B350->methods->ShouldSkipCursorRead(g_InputSystem_14D40B350, input->mouseDevice))
        return;

    int screenWidth, screenHeight;
    g_Engine_14D415040->methods->GetScreenSize(g_Engine_14D415040, &screenWidth, &screenHeight);
    const int halfScreenWidth = screenWidth >> 1;
    const int halfScreenHeight = screenHeight >> 1;
    const s64 adjustedHalfHeight = halfScreenHeight + g_Engine_14D415040->methods->GetScreenYOffset(g_Engine_14D415040);
    int posX, posY;
    g_CursorInput_14D40B380->methods->ReadCursor(g_CursorInput_14D40B380, &posX, &posY);
    posX -= halfScreenWidth;
    posY = static_cast<int>(posY - adjustedHalfHeight);
    int windowWidth, windowHeight;
    g_Surface_14D40B3B0->methods->GetWindowSize(g_Surface_14D40B3B0, &windowWidth, &windowHeight);
    posX += windowWidth / 2;
    posY += windowHeight / 2;

    if (unclampedX)
        *unclampedX = posX;
    if (unclampedY)
        *unclampedY = posY;

    posX = posX < 0 ? 0 : posX;
    int unusedWidthLimit, unusedClamp;
    g_Surface_14D40B3B0->methods->GetWindowSize(g_Surface_14D40B3B0, &screenHeight, &unusedWidthLimit);
    if (screenHeight < posX)
    {
        g_Surface_14D40B3B0->methods->GetWindowSize(g_Surface_14D40B3B0, &screenWidth, &unusedClamp);
        posX = screenWidth;
    }

    posY = posY < 0 ? 0 : posY;
    int heightLimit, unusedHeightLimit;
    g_Surface_14D40B3B0->methods->GetWindowSize(g_Surface_14D40B3B0, &unusedHeightLimit, &heightLimit);
    int correctedY = posY;
    if (heightLimit < posY)
    {
        g_Surface_14D40B3B0->methods->GetWindowSize(g_Surface_14D40B3B0, &unusedClamp, &screenHeight);
        correctedY = screenHeight;
    }

    *x = posX;
    *y = correctedY;
}
