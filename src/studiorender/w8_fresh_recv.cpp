// @decomp-flags /GA
#include "tier0/platform.h"

namespace W8FreshRecv
{
struct RecvTable
{
    byte pad[0x4bc];
    int m_nClassSize;
};

using RecvVarProxyFn = void (*)();

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, struct RecvProp*, int, const char*);

extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E10();
extern "C" void Proxy_1405A7E30();
extern "C" void Proxy_1405A7E90();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_14060A180();
extern "C" void Proxy_14060A2A0();
extern "C" void Proxy_14060A370();
extern "C" void Proxy_140744890();
extern "C" void Proxy_1407EF280();
extern "C" void Proxy_1407EF290();
extern "C" void Proxy_1407EF2A0();
extern "C" void Proxy_1407EF2C0();
extern "C" void Proxy_1407EF2E0();
extern "C" void Proxy_1407EF330();

extern "C" RecvTable Recv_1422E5E00; // DT_InfoTarget
extern "C" RecvTable Recv_1422E77A0; // DT_TEScriptParticleSystem
extern "C" RecvTable Recv_142315CB0; // DT_TEScriptParticleSystemOnEntity
extern "C" RecvTable Recv_1423177C0; // DT_BaseGrenade
extern "C" RecvTable Recv_14231A670; // DT_CPropDoor
extern "C" RecvTable Recv_14231EE70; // DT_CollisionProperty

extern "C" RecvTable Base_141F1EAB0; // DT_BaseTempEntity
extern "C" RecvTable Base_141F22920; // HighlightSettings
extern "C" RecvTable Base_14233A7F0; // DT_Projectile

struct RecvProp
{
    int type, offset, flags, size, extra, bits;
    int length, pad;
    RecvTable* table;
    const char* name;
    byte reserved[24];
    RecvVarProxyFn proxy, tableProxy;
    int stride, count;
    void* owner;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, sizeof(RecvProp));
        count = 1;
        stride = -1;
    }

    FORCEINLINE RecvProp(const char* label, int kind, int at, int width, RecvVarProxyFn fn = nullptr, int options = 0)
    {
        Reset();
        if (kind == 4)
        {
            flags = 0;
            offset = at;
            type = kind;
            name = label;
            bits = 0;
            length = options;
            proxy = fn;
            return;
        }
        if (!at)
        {
            flags = 0;
            size = width;
            name = label;
            type = kind;
            offset = at;
            extra = 0;
            bits = 0;
            proxy = fn;
            return;
        }
        name = label;
        if (!kind || kind == 7)
        {
            flags = 0;
            extra = 0;
            size = width;
            name = label;
            offset = at;
            type = kind;
        }
        else
        {
            flags = 0;
            size = width;
            name = label;
            offset = at;
            type = kind;
        }
        bits = options;
        proxy = fn;
    }

    FORCEINLINE RecvProp(const char* label, RecvTable* base, int at, bool isBase = false, RecvVarProxyFn fn = Proxy_1405A8010)
    {
        Reset();
        if (!isBase)
        {
            tableProxy = fn;
            table = base;
            offset = at;
            flags = 0;
            name = label;
            type = 10;
            bits = 0;
            return;
        }
        table = base;
        offset = at;
        flags = 0;
        name = label;
        type = 10;
        bits = 0;
        tableProxy = fn;
    }
};
}
using namespace W8FreshRecv;

// @decomp va=0x1407fd2f0 symbol=Init_DT_TEScriptParticleSystem status=cleaned name=ClientClassInit<DT_TEScriptParticleSystem> subsys=animation
extern "C" DECOMP_NOINLINE int Init_DT_TEScriptParticleSystem()
{
    Recv_1422E77A0.m_nClassSize = 0x50;
    static RecvProp props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "DT_TEScriptParticleSystem", &Base_141F1EAB0, 0x0, true },
        { "m_effectIndex", 0, 0x28, 4 },
        { "m_origin", 2, 0x2c, 12 },
        { "m_controlPoint1", 2, 0x44, 12 },
        { "m_angles", 2, 0x38, 12 },
    };
    InitRecvTable_1405A7AA0(&Recv_1422E77A0, props + 1, 5, "DT_TEScriptParticleSystem");
    return 1;
}

// @decomp va=0x1407fd650 symbol=Init_DT_TEScriptParticleSystemOnEntity status=cleaned name=ClientClassInit<DT_TEScriptParticleSystemOnEntity> subsys=animation
extern "C" DECOMP_NOINLINE int Init_DT_TEScriptParticleSystemOnEntity()
{
    Recv_142315CB0.m_nClassSize = 0x40;
    static RecvProp props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "DT_TEScriptParticleSystemOnEntity", &Base_141F1EAB0, 0x0, true },
        { "m_effectIndex", 0, 0x28, 4 },
        { "m_ent", 0, 0x2c, 4, Proxy_140744890 },
        { "m_attachType", 0, 0x30, 4 },
        { "m_attachType2", 0, 0x38, 4 },
        { "m_attachmentIndex", 0, 0x34, 4 },
        { "m_attachmentIndex2", 0, 0x3c, 4 },
    };
    InitRecvTable_1405A7AA0(&Recv_142315CB0, props + 1, 7, "DT_TEScriptParticleSystemOnEntity");
    return 1;
}

// @decomp va=0x1407ef350 symbol=Init_DT_CollisionProperty status=cleaned name=ClientClassInit<DT_CollisionProperty> subsys=animation
extern "C" DECOMP_NOINLINE int Init_DT_CollisionProperty()
{
    Recv_14231EE70.m_nClassSize = 0x80;
    static RecvProp props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "m_vecMins", 2, 0x10, 12, Proxy_1407EF2A0 },
        { "m_vecMaxs", 2, 0x1c, 12, Proxy_1407EF2C0 },
        { "m_nSolidType", 0, 0x2c, 1, Proxy_1407EF280 },
        { "m_usSolidFlags", 0, 0x28, 4, Proxy_1407EF290 },
        { "m_nSurroundType", 0, 0x3c, 1, Proxy_1407EF330 },
        { "m_triggerBloat", 0, 0x2d, 1, Proxy_1407EF330 },
        { "m_collisionDetailLevel", 0, 0x2e, 1, Proxy_1405A7E00, 2 },
        { "m_vecSpecifiedSurroundingMins", 2, 0x48, 12, Proxy_1407EF2E0 },
        { "m_vecSpecifiedSurroundingMaxs", 2, 0x54, 12, Proxy_1407EF2E0 },
    };
    InitRecvTable_1405A7AA0(&Recv_14231EE70, props + 1, 9, "DT_CollisionProperty");
    return 1;
}

// @decomp va=0x1407dd190 symbol=Init_DT_BaseGrenade status=cleaned name=ClientClassInit<DT_BaseGrenade> subsys=animation
extern "C" DECOMP_NOINLINE int Init_DT_BaseGrenade()
{
    Recv_1423177C0.m_nClassSize = 0x28c0;
    static RecvProp props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "DT_BaseGrenade", &Base_14233A7F0, 0x0, true },
        { "m_DmgRadius", 1, 0x2804, 4 },
        { "m_doesExplode", 0, 0x2801, 1, Proxy_1405A7E00 },
        { "m_parentAttachmentType", 0, 0x20, 4, nullptr, 16 },
        { "m_parentAttachmentHitbox", 0, 0x7f4, 4 },
        { "moveparent", 0, 0x1c, 4, Proxy_140744890, 16 },
        { "m_parentAttachmentIndex", 0, 0x7f0, 4 },
        { "m_parentAttachmentModel", 0, 0x7f8, 4 },
        { "m_baseTakeDamage", 0, 0x754, 1, Proxy_1405A7E00 },
        { "m_invulnerableToDamageCount", 0, 0x758, 4 },
        { "m_cloakEndTime", 1, 0x19c, 4, Proxy_14060A370, 8 },
        { "m_cloakFadeInEndTime", 9, 0x1a0, 4, Proxy_1405A7B90, 8 },
        { "m_cloakFadeOutStartTime", 1, 0x1a4, 4, Proxy_14060A370, 8 },
        { "m_cloakFadeInDuration", 1, 0x1a8, 4 },
        { "m_cloakFlickerAmount", 1, 0x1ac, 4 },
        { "m_cloakFlickerEndTime", 9, 0x1b0, 4, Proxy_1405A7B90, 8 },
        { "m_ziplineGrenadeExpectedEndPosition", 2, 0x2890, 12 },
    };
    InitRecvTable_1405A7AA0(&Recv_1423177C0, props + 1, 17, "DT_BaseGrenade");
    return 1;
}

// @decomp va=0x1407ec110 symbol=Init_DT_InfoTarget status=cleaned name=ClientClassInit<DT_InfoTarget> subsys=animation
extern "C" DECOMP_NOINLINE int Init_DT_InfoTarget()
{
    Recv_1422E5E00.m_nClassSize = 0xa00;
    static RecvProp props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "m_cellX", 0, 0x48, 4, nullptr, 16 },
        { "m_cellY", 0, 0x4c, 4, nullptr, 16 },
        { "m_cellZ", 0, 0x50, 4, nullptr, 16 },
        { "m_localOrigin", 2, 0x54, 12, nullptr, 16 },
        { "m_localAngles", 2, 0x428, 12, nullptr, 1 },
        { "moveparent", 0, 0x1c, 4, Proxy_140744890, 16 },
        { "m_parentAttachmentType", 0, 0x7ec, 4 },
        { "m_parentAttachmentIndex", 0, 0x7f0, 4 },
        { "m_parentAttachmentHitbox", 0, 0x7f4, 4 },
        { "m_parentAttachmentModel", 0, 0x7f8, 4 },
        { "m_iTeamNum", 0, 0x3f0, 4 },
        { "m_iName", 4, 0x521, 0, Proxy_1405A7E30, 260 },
        { "m_scriptNameIndex", 0, 0x628, 4, Proxy_14060A180 },
        { "m_instanceNameIndex", 0, 0x62c, 4, Proxy_14060A2A0 },
        { "m_iSignifierName", 4, 0x518, 0, Proxy_1405A7E90, 8 },
        { "m_hOwnerEntity", 0, 0x43c, 4, Proxy_140744890 },
        { "m_firstChildEntityLink", 0, 0x9e0, 4 },
        { "m_firstParentEntityLink", 0, 0x9e4, 4 },
    };
    InitRecvTable_1405A7AA0(&Recv_1422E5E00, props + 1, 18, "DT_InfoTarget");
    return 1;
}

