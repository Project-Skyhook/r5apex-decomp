// Server send init dt base entity.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace Send_DT_BaseEntity
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" void Proxy_140CE0620();
extern "C" void Proxy_14034F7E0();
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2 || (options & 0x40000))
                size = width;
            bits = nbits;
            if (codec > 2 && !(options & 0x40000))
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            type = kind;
            offset = at;
            name = label;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
        encoding = 128;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, Proxy fn)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        int options = flags;
        table = base;
        tableProxy = fn;
        encoding = 128;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            options |= 0x100;
        if (!at && fn == Proxy_14034F7D0)
            options |= 0x400;
        flags = options;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" void Proxy_140CE0A30();
extern "C" Table Base_14236ECA0;
extern "C" void Proxy_14034F790();
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" void Proxy_14034F6E0();
extern "C" void Proxy_140E06000();
extern "C" void Proxy_140CE0520();
extern "C" Table Base_1423A4ED0;
extern "C" void Proxy_140CE0670();
extern "C" Table Base_1423A5C20;
extern "C" void Proxy_140CE0690();
extern "C" Property SendFloat_14034F860(const char*, int, int, int, int, float, float, Proxy, byte);
struct Table
{
    Property* properties; // +0x00
    int              count; // +0x08
    u8              m_pad0C[0x4A4];
    u32             m_nVal4B0;  // +0x4B0
    u32             m_pad4B4;
    const char*        name;   // +0x4B8
    u64             m_u4C0;     // +0x4C0
    u64             m_u4C8;     // +0x4C8
    u64             m_u4D0;     // +0x4D0
    u64             m_u4D8;     // +0x4D8
    u64             m_u4E0;     // +0x4E0
    u64             m_u4E8;     // +0x4E8
    u64             m_u4F0;     // +0x4F0
    int              m_nIdx4F8;  // +0x4F8
    u32             m_pad4FC;
    u8              flags;// +0x500
    u8              m_pad501[7];
    u64             m_u508;     // +0x508
};

static DECOMP_NOINLINE void ConstructTable_140350580(Table* self, Property* slots, int count, const char* cb)
{
    self->flags &= 0xFC;
    self->name = cb;
    self->m_u508 = 0;
    self->properties = slots;
    self->count = count;
    self->m_u4C0 = 0;
    self->m_nVal4B0 = 0;
    self->m_nIdx4F8 = -1;
    for (int i = 0; i < count; ++i)
        slots[i].owner = self;
    self->m_u4D0 = 0;
    self->m_u4C8 = 0;
    self->m_u4D8 = 0;
    self->m_u4E8 = 0;
    self->m_u4E0 = 0;
    self->m_u4F0 = 0;
}


extern "C" Table SendTable_1423A3C20;
}
using namespace Send_DT_BaseEntity;

// @decomp va=0x140ce1530 symbol=SendInit_DT_BaseEntity status=cleaned name=SendInit_DT_BaseEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseEntity()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr),
        Property("m_cellX", 0x548, 4, 6, 0x1, Proxy_140CE0880, 0, 32),
        Property("m_cellY", 0x54c, 4, 6, 0x1, Proxy_140CE0910, 0, 32),
        Property("m_cellZ", 0x550, 4, 6, 0x1, Proxy_140CE09A0, 0, 32),
        Property("m_localOrigin", 0x500554, 12, 11, 0x2000, Proxy_140CE0A30, 2, 32, 0.0f, -121121.125f, 2047.0f),
        Property("m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780),
        Property("m_Collision", &Base_14236ECA0, 0x328, 0x100),
        Property("m_nRenderFX", 0xdc, 1, 8, 0x1, Proxy_14034F770),
        Property("m_nRenderMode", 0xdd, 1, 8, 0x1, Proxy_14034F770),
        Property("m_fEffects", 0xc8, 4, 16, 0x1, nullptr),
        Property("m_clrRender", 0xe0, 4, 32, 0x1, Proxy_14034F790),
        Property("m_clIntensity", 0xe4, 1, 8, 0x1, Proxy_14034F770),
        Property("m_bRenderWithViewModels", 0xfc, 1, 1, 0x1, Proxy_14034F770),
        Property("m_iTeamNum", 0x594, 4, 7, 0x1, nullptr),
        Property("m_teamMemberIndex", 0x598, 4, 32, 0x0, nullptr),
        Property("m_squadID", 0x59c, 4, 32, 0x0, nullptr),
        Property("m_grade", 0x5a0, 4, 32, 0x0, nullptr),
        Property("m_ignorePredictedTriggerFlags", 0x5a4, 4, 2, 0x1, nullptr),
        Property("m_passThroughFlags", 0x5a8, 4, 2, 0x1, nullptr),
        Property("m_passThroughThickness", 0x5ac, 4, 32, 0x0, nullptr),
        Property("m_passThroughDirection", 0x5b0, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_CollisionGroup", 0x3a4, 4, 6, 0x1, nullptr),
        Property("m_contents", 0x3a8, 4, 32, 0x1, nullptr),
        Property("m_collideWithOwner", 0x3ac, 1, 1, 0x1, Proxy_14034F770),
        Property("m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_dissolveEffectEntityHandle", 0x5c0, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr),
        Property("m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr),
        Property("m_attachmentLerpStartTime", 0x2d8, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_attachmentLerpEndTime", 0x2dc, 4, 32, 0x0, nullptr, 9, 128),
        SendVector_14034FA00("m_attachmentLerpStartOrigin", 0x5002e0, 12, 11, 2, 0.0f, -121121.125f, nullptr, 128),
        Property("m_attachmentLerpStartAngles", 0x3002ec, 12, 13, 0x40008, Proxy_14034F6E0, 2, 128, 0.0f, 359.9560546875f, 22.755556106567383f),
        Property("m_iName", 0x238, 0, 0, 0x0, Proxy_140E06000, 4, 128),
        Property("m_scriptNameIndex", 0x240, 4, 12, 0x1, nullptr),
        Property("m_instanceNameIndex", 0x244, 4, 12, 0x1, nullptr),
        Property("m_holdUsePrompt", 0x2c8, 0, 0, 0x0, Proxy_140E06000, 4, 128),
        Property("m_pressUsePrompt", 0x2d0, 0, 0, 0x0, Proxy_140E06000, 4, 128),
        Property("m_iSignifierName", 0x5c8, 0, 0, 0x0, Proxy_140E06000, 4, 128),
        Property("movetype", 0x308, 1, 5, 0x10001, Proxy_14034F770),
        Property("movecollide", 0x309, 1, 3, 0x1, Proxy_14034F770),
        Property("m_localAngles", 0x300560, 12, 13, 0x40208, Proxy_140CE0520, 2, 1, 0.0f, 359.9560546875f, 22.755556106567383f),
        Property("predictable_id", &Base_1423A4ED0, 0x0, Proxy_140CE0670),
        Property("m_fadeDist", 0x5c4, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_visibilityFlags", 0x4c4, 4, 6, 0x1, nullptr),
        Property("m_bossPlayer", 0x620, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_usableType", 0x624, 4, 21, 0x1, nullptr),
        Property("m_usablePriority", 0x628, 4, 3, 0x1, nullptr),
        Property("m_usableDistanceOverride", 0x62c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_usableFOV", 0x630, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_usePromptSize", 0x634, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendArray_140350190("m_spottedByTeams", 0xa40, 8, 4, Property("m_spottedByTeams", 0xa40, 8, 64, 0x1, nullptr, 7, 128), Proxy_14034F7D0, 128),
        Property("m_phaseShiftFlags", 0x4a0, 4, 3, 0x1, nullptr),
        Property("m_baseTakeDamage", 0x4a4, 1, 3, 0x1, Proxy_14034F770),
        Property("m_invulnerableToDamageCount", 0x4a8, 4, 32, 0x1, nullptr),
        Property("m_shieldHealth", 0xab8, 4, 32, 0x0, nullptr),
        Property("m_shieldHealthMax", 0xabc, 4, 32, 0x0, nullptr),
        Property("m_firstChildEntityLink", 0xac0, 4, 14, 0x1, nullptr),
        Property("m_firstParentEntityLink", 0xac4, 4, 14, 0x1, nullptr),
        Property("HighlightSettings", &Base_1423A5C20, 0x0, Proxy_140CE0690),
        Property("m_bIsSoundCodeControllerValueSet", 0xac8, 1, 1, 0x1, Proxy_14034F770),
        SendFloat_14034F860("m_flSoundCodeControllerValue", 0xacc, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        Property("m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr),
        Property("m_realmsBitMask", 0xae8, 8, 64, 0x1, nullptr, 7, 128)
    };
    ConstructTable_140350580(&SendTable_1423A3C20, props + 1, 63, "DT_BaseEntity");
    return 1;
}
