// Source Engine networksystem: CVEngineServer::SetServerValues implementation.
#include "tier0/platform.h"

extern "C" int g_ServerValues_1634DE45C[9];
extern "C" byte g_ServerDirty_14B37CA62;

// @decomp va=0x140315680 symbol=SetServerValues_140315680 status=cleaned name=CVEngineServer::SetServerValues subsys=network
extern "C" DECOMP_NOINLINE void SetServerValues_140315680(void*, int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
    int* values = g_ServerValues_1634DE45C;
    int oldA = values[0];
    int oldC = values[2];
    int oldD = values[3];
    values[0] = a;
    values[1] = b;
    values[2] = c;
    values[3] = d;
    values[4] = e;
    values[5] = f;
    values[6] = g;
    values[7] = h;
    values[8] = i;
    if (oldA != a)
    {
        if (!g_ServerDirty_14B37CA62)
            g_ServerDirty_14B37CA62 = 1;
    }
    else if (oldC != c || oldD != d)
    {
        if (!g_ServerDirty_14B37CA62)
            g_ServerDirty_14B37CA62 = 1;
    }
}
