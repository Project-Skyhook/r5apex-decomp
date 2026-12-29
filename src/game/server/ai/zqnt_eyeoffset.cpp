// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
    bool operator==(const Vector& b) const
    {
        return x == b.x && y == b.y && z == b.z;
    }
    void Set(const Vector& v) { x = v.x; y = v.y; z = v.z; }
    void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};
struct Header
{
    byte pad[0x54];
    Vector eye;
};
struct Studio
{
    void* reserved;
    Header* header;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        void* (*GetModel)(ModelInfo*, int);
        void* pad[8];
        void (*GetModelBounds)(ModelInfo*, void*, Vector*, Vector*);
    }* methods;
};
struct Settings
{
    byte pad[0x19e0];
    bool customOffset;
    byte pad2[0x1a70 - 0x19e1];
    Vector eye;
    byte pad3[0x1e10 - 0x1a7c];
};
struct NPC
{
    struct Methods
    {
        void* pad[61];
        int (*Classify)(NPC*);
    }* methods;
    byte pad[0xde - 8];
    short model;
    byte pad2[0xfd8 - 0xe0];
    Studio* studio;
    byte pad3[0x5b40 - 0xfe0];
    int settings;
    byte pad4[0x5c6c - 0x5b44];
    Vector eye;
};
extern "C" ModelInfo* g_Models_14D4EC360;
extern "C" Settings* g_Settings_165E4B850;
extern "C" Vector g_Zero_167215060;
extern "C" void LockStudio_140B4F170(NPC*);
extern "C" Studio* GetStudio_140B38A40(NPC*);
extern "C" void SetEyeOffset_140E9B750(NPC*, const Vector*, bool);
}

// @decomp va=0x140e9b520 symbol=InitEyeOffset_140E9B520 status=cleaned name=InitEyeOffset subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void InitEyeOffset_140E9B520(NPC* npc)
{
    int index = npc->model;
    if (!npc->studio && g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, index))
        LockStudio_140B4F170(npc);
    if (npc->studio && npc->studio->header)
    {
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(g_Settings_165E4B850), 0, &address);
        u64 offset;
        _addcarry_u64(0, sizeof(Settings) * npc->settings, 0, &offset);
        _addcarry_u64(0, offset, 0, &offset);
        Settings& info = *reinterpret_cast<Settings*>(offset + address);
        if (info.customOffset)
        {
            npc->eye.x = info.eye.x;
            npc->eye.y = info.eye.y;
            npc->eye.z = info.eye.z;
        }
        if (g_Zero_167215060 == npc->eye)
        {
            if (Studio* studio = GetStudio_140B38A40(npc))
            {
                Vector eye = studio->header->eye;
                npc->eye.Set(eye.x, eye.y, eye.z);
            }
        }
        if (g_Zero_167215060 == npc->eye)
        {
            npc->methods->Classify(npc);
            Vector mins, maxs;
            void* model = g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, npc->model);
            g_Models_14D4EC360->methods->GetModelBounds(g_Models_14D4EC360, model, &mins, &maxs);
            float x = (static_cast<const volatile Vector&>(maxs).x + mins.x) * 0.5f;
            float y = (maxs.y + mins.y) * 0.5f;
            _ReadWriteBarrier();
            npc->eye.x = x;
            npc->eye.y = y;
            npc->eye.z = (maxs.z - mins.z) * 0.75f + mins.z;
        }
    }
    else
        npc->eye.Set(g_Zero_167215060);
    SetEyeOffset_140E9B750(npc, &npc->eye, false);
}
