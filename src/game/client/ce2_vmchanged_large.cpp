#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_BaseViewModel::vfunc_9 (ViewModelChanged).
// ---------------------------------------------------------------------------

namespace ViewChanges
{
struct Entry
{
    byte *entity;
    unsigned serial;
    byte pad[20];
};
struct List
{
    byte **entries;
    byte pad[16];
    int count;
    FORCEINLINE int Find(byte *model)
    {
        int index = 0;
        if (index >= count)
            return -1;
        byte **iter = entries;
        for (; index < count; ++index, ++iter)
            if (*iter == model)
                return index;
        return -1;
    }
};

extern "C"
{
    extern List g_Models_16434DC40;
    extern Entry g_Entities_141F33F58[];
    extern bool g_InPrediction_1423312E8;
    extern bool g_FirstTime_1423312F8;
    extern float *g_Globals_14171F448;
    void BaseChange_1405F5FC0(byte*);
    void Reset_1409048D0(byte*, int);
    int GetActivity_1405FA690(byte*, int);
    void Update_140899250(byte*, float, int);
}

template<class T>
static FORCEINLINE T& Field(byte *self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE byte *Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Entities_141F33F58[(u16)handle];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

// @decomp va=0x140628ca0 symbol=ViewModelChanged_140628CA0 status=cleaned name=C_BaseViewModel::vfunc_9 subsys=client_entities
extern "C" void ViewModelChanged_140628CA0(byte *self)
{
    BaseChange_1405F5FC0(self);
    int model = Field<short>(self, 0x90);
    if (Field<int>(self, 0x1ae4) != model && model != Field<int>(self, 0x1ae8)
        && (!g_InPrediction_1423312E8 || g_FirstTime_1423312F8))
    {
        byte *owner = Resolve(Field<unsigned>(self, 0x1aac));
        if (owner && owner[0x26b2])
            Reset_1409048D0(self + 0x808, 0);
        Field<int>(self, 0x1ae8) = model;
    }

    if (!self[0x7e4])
        return;
    byte *viewModel = self - 0x18;
    if (g_Models_16434DC40.Find(viewModel) != -1 &&
        Field<int>(self, 0x1ae4) != Field<short>(self, 0x90) &&
        Field<int*>(self, 0xc0)[24] != Field<int*>(self, 0xc8)[24])
    {
        int activity = GetActivity_1405FA690(viewModel, Field<int>(self, 0xf14));
        if (activity == 451 || activity == 455)
            Update_140899250(self + 0xba8, g_Globals_14171F448[10], Field<int>(self, 0x1a38));
    }
}
}
