// HUD auto-text elements: timers and constructor.

#include <stdint.h>
#include <string.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uint64_t u64;

namespace AgW5eHudAuto {

struct Label;
struct LabelMethods {
    void* slots0[5];
    void (*Repaint)(Label*);                         // +0x28
    void* slots1[66];
    void (*Layout)(Label*, bool, bool);              // +0x240
    void* slots2[183];
    void (*SetHotkey)(Label*, u16);                  // +0x800
    void* slots3[15];
    u16 (*FindWide)(Label*, const wchar_t*);         // +0x880
    u16 (*FindNarrow)(Label*, const char*);          // +0x888
};

struct Localize {
    struct Table {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*); // +0x58
    }* methods;
};

struct Image;
struct Label {
    LabelMethods* methods;
    byte pad08[0x280];
    Image* text;                                     // +0x288
    byte pad290[0x69];
    bool wrap;                                       // +0x2F9
    bool currentWrap;                                // +0x2FA
    bool center;                                     // +0x2FB
    bool currentCenter;                              // +0x2FC
};

struct Globals {
    u8 pad00[0x10];
    float curtime;                                   // +0x10
};

struct HudTimer {
    u8 pad00[0x20];
    Label* label;
    float time;
    s32 minutes;
    s32 seconds;
};

struct UtlString {
    char* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    s64 m_nLen;

    FORCEINLINE void Init() {
        m_pMem = nullptr;
        m_nAlloc = 0;
        m_nGrow = 0;
        m_nLen = 0;
    }
};

struct Vec3_ha {
    float x, y, z;
};

struct AutoTextVecCtor {
    void* vtbl;
    u8 m_bFlag8;
    u8 pad09[7];
    u64 q10;
    u64 q18;
    void* m_pLabel;
    UtlString m_str;
    Vec3_ha m_vec;
    u8 m_bFlag54;
};

struct AutoTextCtor {
    void* vtbl;
    u8 m_bFlag8;
    u8 pad09[7];
    u64 q10;
    u64 q18;
    Label* m_pLabel;
    s32 m_nParam;
    u32 pad2C;
    UtlString m_s1;
    UtlString m_s2;
    UtlString m_s3;
    float m_flVal90;
    s32 m_nCache94;
    s32 m_nCache98;
    s32 m_nCache9C;
    s32 m_nCacheA0;
};

extern "C" {
    Localize* g_localize_ha;
    Globals* g_globals_ha;
    float MathCeil_12009e0_ha(float);
    s32 Format_47cbe0_ha(char*, size_t, const char*, ...);
    void SetText_4fee10_ha(Image*, const char*, const char**, s32);
    void UtlString_Set_47fa30_ha(UtlString*, const char*, s64);
    u8 g_vtbl_AutoText_971e80_ha;
    u8 g_vtbl_AutoText_972f70_ha;
}

static FORCEINLINE void UpdateTwo(Label* label, const char* token, const char** args) {
    const char* values[] = { args[0], args[1] };
    SetText_4fee10_ha(label->text, token, values, 2);
    auto methods = label->methods;
    methods->SetHotkey(label, label->methods->FindWide(label, g_localize_ha->methods->Find(g_localize_ha, token)));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}

} // namespace AgW5eHudAuto

using namespace AgW5eHudAuto;

// @decomp va=0x14096fcd0 size=298 status=cleaned symbol=HudAutoText_Uptime__Update_ha
extern "C" DECOMP_NOINLINE void HudAutoText_Uptime__Update_ha(HudTimer* timer) {
    s32 total = static_cast<s32>(MathCeil_12009e0_ha(g_globals_ha->curtime - timer->time));
    if (total < 0) {
        total = 0;
    }
    s32 minutes = total / 60;
    s32 seconds = total % 60;
    if (minutes != timer->minutes || seconds != timer->seconds) {
        char m[3], s[3];
        Format_47cbe0_ha(m, sizeof(m), "%d", minutes);
        Format_47cbe0_ha(s, sizeof(s), "%02d", seconds);
        const char* args[2] = { m, s };
        UpdateTwo(timer->label, "#HudAutoText_Uptime", args);
    }
}

// @decomp va=0x14096fe00 size=298 status=cleaned symbol=HudAutoText_CountdownTime__Update_ha
extern "C" DECOMP_NOINLINE void HudAutoText_CountdownTime__Update_ha(HudTimer* timer) {
    s32 total = static_cast<s32>(MathCeil_12009e0_ha(timer->time - g_globals_ha->curtime));
    if (total < 0) {
        total = 0;
    }
    s32 minutes = total / 60;
    s32 seconds = total % 60;
    if (minutes != timer->minutes || seconds != timer->seconds) {
        char m[3], s[3];
        Format_47cbe0_ha(m, sizeof(m), "%d", minutes);
        Format_47cbe0_ha(s, sizeof(s), "%02d", seconds);
        const char* args[2] = { m, s };
        UpdateTwo(timer->label, "#HudAutoText_CountdownTime", args);
    }
}

// @decomp va=0x140971e80 size=293 status=cleaned symbol=HudAutoText_Ctor_971e80_ha
extern "C" DECOMP_NOINLINE AutoTextCtor* HudAutoText_Ctor_971e80_ha(
    AutoTextCtor* self, Label* label, s32 param, const char* s1, const char* s2, const char* s3, float f90
) {
    self->m_bFlag8 = 1;
    self->q10 = 0;
    self->q18 = 0;
    self->vtbl = &g_vtbl_AutoText_971e80_ha;
    self->m_pLabel = label;
    self->m_nParam = param;
    self->m_s1.Init();
    UtlString_Set_47fa30_ha(&self->m_s1, s1, s1 ? (static_cast<s64>(strlen(s1)) + 1) : 0);
    self->m_s2.Init();
    UtlString_Set_47fa30_ha(&self->m_s2, s2, s2 ? (static_cast<s64>(strlen(s2)) + 1) : 0);
    self->m_s3.Init();
    UtlString_Set_47fa30_ha(&self->m_s3, s3, s3 ? (static_cast<s64>(strlen(s3)) + 1) : 0);
    self->m_flVal90 = f90;
    self->m_nCache94 = 0x7FFFFFFF;
    self->m_nCache98 = 0x7FFFFFFF;
    self->m_nCache9C = 0x7FFFFFFF;
    self->m_nCacheA0 = 0x7FFFFFFF;
    return self;
}

// @decomp va=0x140972f70 size=138 status=cleaned symbol=AutoTextCtor_972f70_ha
extern "C" DECOMP_NOINLINE AutoTextVecCtor* AutoTextCtor_972f70_ha(
    AutoTextVecCtor* self, void* label, const char* str, const Vec3_ha* vec, u8 flag
) {
    self->m_bFlag8 = 1;
    self->q10 = 0;
    self->q18 = 0;
    self->vtbl = &g_vtbl_AutoText_972f70_ha;
    self->m_pLabel = label;
    self->m_str.Init();
    UtlString_Set_47fa30_ha(&self->m_str, str, str ? (static_cast<s64>(strlen(str)) + 1) : 0);
    self->m_vec = *vec;
    self->m_bFlag54 = flag;
    return self;
}
