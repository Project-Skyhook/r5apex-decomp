// @decomp-ltcg
// Source Engine animation: Formats a short debug string identifying an entity in a rotating buffer.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct PlayerInfo
{
    byte pad0[0x16b8];
    const char* nameData;   // 0x16b8
    byte pad16c0[0x1318];
    u16 nameId;             // 0x29d8
};

struct ClassInfo
{
    byte pad0[0xaa0];
    const char* name;       // 0xaa0
};

struct Entity
{
    struct VTable
    {
        void* pad0[0x450 / 8];
        const char* (*GetClassname)(Entity*);   // 0x450
        void* pad458[0x60 / 8];
        bool (*IsPlayer)(Entity*);              // 0x4b8
        void* pad4c0[0x140 / 8];
        PlayerInfo* (*GetPlayerInfo)(Entity*);  // 0x600
    }* vtable;
    byte pad08[0x30];
    int entIndex;           // 0x38
    byte pad3C[0x4e5];
    char targetName[0x10f]; // 0x521
    char scriptName[0x10];  // 0x630
};

extern "C" int g_RingIdx_16A2D68F8;
extern "C" char g_RingBuf_16A2D6A10[8][128];
extern "C" void* g_PlayerMgr_14D414740;
extern "C" const char g_Empty_141324120[];
extern "C" byte g_TypeSrc_142888A58[];
extern "C" byte g_TypeDst_142888D08[];
extern "C" const char* LookupPlayerName_Raw(Entity*, int);
static DECOMP_NOINLINE const char* LookupPlayerName_14068DB80(Entity*, int idx) { return LookupPlayerName_Raw(nullptr, idx); }
extern "C" u16 InvalidNameId_140C73030();
extern "C" ClassInfo* DynamicCast_14119FA5C(Entity*, int, void*, void*, int);
extern "C" void Sprintf_14047CBE0(char* dst, int size, const char* fmt, ...);
}

// @decomp va=0x1407dc230 symbol=FormatEntityDebugName_1407DC230 status=cleaned name=sub_1407dc230 subsys=animation
extern "C" DECOMP_NOINLINE const char* FormatEntityDebugName_1407DC230(Entity* ent)
{
    if (!ent)
        return "<<null>>";

    g_RingIdx_16A2D68F8 = (g_RingIdx_16A2D68F8 + 1) & 7;

    const char* name = nullptr;
    if (ent->vtable->IsPlayer(ent))
    {
        Entity* player = PointerOps::ThroughCarry(ent)->vtable->IsPlayer(ent) ? ent : nullptr;
        if (g_PlayerMgr_14D414740)
            name = LookupPlayerName_14068DB80(ent, player->entIndex);
        else
            name = g_Empty_141324120;
    }
    else if (ent->vtable->GetPlayerInfo(ent))
    {
        PlayerInfo* info = ent->vtable->GetPlayerInfo(ent);
        u16 id = info->nameId;
        if (id == InvalidNameId_140C73030())
            name = g_Empty_141324120;
        else
            name = info->nameData + 6;
    }
    else
    {
        name = ent->scriptName;
        if (!name[0])
        {
            name = ent->targetName;
            if (!name || !name[0])
            {
                ClassInfo* cls = DynamicCast_14119FA5C(ent, 0, g_TypeSrc_142888A58, g_TypeDst_142888D08, 0);
                name = (cls && cls->name) ? cls->name : nullptr;
            }
        }
    }

    const char* clsName = ent->vtable->GetClassname(ent);
    if (name)
        Sprintf_14047CBE0(g_RingBuf_16A2D6A10[g_RingIdx_16A2D68F8], 128, "%s %s [%i]", clsName, name, ent->entIndex);
    else
        Sprintf_14047CBE0(g_RingBuf_16A2D6A10[g_RingIdx_16A2D68F8], 128, "%s [%i]", clsName, ent->entIndex);

    return g_RingBuf_16A2D6A10[g_RingIdx_16A2D68F8];
}
