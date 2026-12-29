// Source Engine: Color correction slot removal and current state query.
#include "tier0/platform.h"

extern "C" {
    void ColorCorr_ReleaseSlot(void* slot);            // 0x1403aa690
    void ColorCorr_Refresh();                          // 0x1403aa780
    void ColorCorr_FillEntries(void* self, void* out); // 0x1403aa1d0
}

extern u8 g_ColorCorrMgr[];   // 0x14c199fc0
extern u8 g_ColorCorrSlots[]; // 0x14c19a048

struct ColorCorrEntry44
{
    u8 active;
    u8 pad01[0x2b];
};

struct ColorCorrTable
{
    u8 pad00[0x08];
    s32 handles[32];
};

struct ColorCorrStateOut
{
    s32 activeCount; // +0x00
    s32 field04;     // +0x04
    u8 entries[0x0c];// +0x08
    u8 flag14;       // +0x14
    u8 pad15[3];
    s32 field18;     // +0x18
    s32 field1c;     // +0x1c
    s32 field20;     // +0x20
    s32 field24;     // +0x24
    s32 field28;     // +0x28
};

struct ColorCorrSysState
{
    u64 pad00;
    u8** entries;    // +0x08
    u8 pad10[0x10];
    s32 count;       // +0x20
    u8 pad24[0x08];
    u8 enabled;      // +0x2c
    u8 pad2d[3];
    s32 field30;     // +0x30
    u8 flag34;       // +0x34
    u8 pad35[3];
    s32 field38;     // +0x38
    s32 field3c;     // +0x3c
    s32 field40;     // +0x40
    s32 field44;     // +0x44
    s32 field48;     // +0x48
};

// @decomp va=0x1403aaa40 symbol=ColorCorr_RemoveByHandle status=cleaned name=sub_1403aaa40 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ColorCorr_RemoveByHandle(s32 handle)
{
    ColorCorrTable* tbl = (ColorCorrTable*)g_ColorCorrMgr;
    for (s64 i = 0; i != 32; ++i)
    {
        if (tbl->handles[i] == handle)
        {
            ColorCorrEntry44* base = (ColorCorrEntry44*)g_ColorCorrSlots;
            ColorCorrEntry44* entry = &base[i];
            if (entry)
            {
                entry->active = 0;
                ColorCorr_ReleaseSlot(entry);
                s64 idx = entry - base;
                tbl->handles[idx] = 0;
                ColorCorr_Refresh();
            }
            return;
        }
    }
}

// @decomp va=0x1403aa480 symbol=CColorCorrectionSystem_GetCurrent status=cleaned name=CColorCorrectionSystem::GetCurrentColorCorrection subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CColorCorrectionSystem_GetCurrent(ColorCorrSysState* self, ColorCorrStateOut* out)
{
    s32 active = 0;
    if (self->enabled)
    {
        for (s32 i = 0; i < self->count && i < 3; ++i)
        {
            if (*(float*)(self->entries[i] + 0x1c) <= 0.0f)
                break;
            ++active;
        }
    }
    out->activeCount = active;
    ColorCorr_FillEntries(self, out->entries);
    out->field04 = self->field30;
    out->flag14 = self->flag34;
    out->field18 = self->field38;
    out->field1c = self->field3c;
    out->field20 = self->field40;
    out->field24 = self->field44;
    out->field28 = self->field48;
}
