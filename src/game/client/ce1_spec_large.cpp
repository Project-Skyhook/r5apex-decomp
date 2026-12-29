// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::HandleSpectatorKeyInput.
// ---------------------------------------------------------------------------

namespace
{
struct Handle
{
    union
    {
        u32 raw;
        struct { u16 index, serial; };
    };
};
struct Info
{
    void* entity;
    unsigned serial;
    byte pad[20];
};
struct Engine
{
    struct Methods
    {
        void* slots[23];
        void (*Command)(Engine*, const char*);
        void* reserved[223];
        bool (*IsPlayingDemo)(Engine*);
        void* reserved248[5];
        bool (*Spectating)(Engine*);
        void* slot254;
        byte (*ViewMode)(Engine*);
    }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" Handle g_Player_141732B04;
extern "C" Info g_Entities_141F33F58[];
extern "C" int ObserverMode_14066D190(void*);
extern "C" bool HasBinding_1405CD3B0(const char*, const char*);

static FORCEINLINE void* Player()
{
    u32 raw = g_Player_141732B04.raw;
    if (raw != 0xffffffff)
    {
        Info& info = g_Entities_141F33F58[u16(raw)];
        if (info.serial == g_Player_141732B04.serial)
            return info.entity;
    }
    return nullptr;
}

static FORCEINLINE bool Spectating()
{
    return g_Engine_14D415040->methods->Spectating(g_Engine_14D415040);
}
}

// @decomp va=0x1405cd470 symbol=HandleSpectatorKeyInput_1405CD470 status=cleaned name=ClientModeShared::HandleSpectatorKeyInput subsys=client_entities
extern "C" DECOMP_NOINLINE int HandleSpectatorKeyInput_1405CD470(void*, int down, int key, const char* binding)
{
    if (!down)
        return 1;
    int mode = ObserverMode_14066D190(Player());
    if (mode == 5 || mode == 6 || mode == 2)
    {
        if (((Spectating() && g_Engine_14D415040->methods->ViewMode(g_Engine_14D415040) == 1) ||
             !Spectating()) && !g_Engine_14D415040->methods->IsPlayingDemo(g_Engine_14D415040))
        {
            switch (key)
            {
            case 108:
            case 126:
                g_Engine_14D415040->methods->Command(g_Engine_14D415040, "spec_next");
                return 0;
            case 109:
            case 127:
                g_Engine_14D415040->methods->Command(g_Engine_14D415040, "spec_prev");
                return 0;
            case 110:
            case 116:
                if (Spectating())
                    g_Engine_14D415040->methods->Command(g_Engine_14D415040, "spec_mode");
                return 0;
            }
        }
    }
    if (binding && (HasBinding_1405CD3B0(binding, "+duck") || HasBinding_1405CD3B0(binding, "+strafe")))
        return 0;
    return 1;
}
