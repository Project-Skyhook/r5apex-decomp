#include "game/client/menu_lookup.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>

struct SimpleString
{
    union
    {
        char m_Buf[16];
        char* m_Ptr;
    };
    size_t m_Size;
    size_t m_Cap;

    void Destroy();
};

struct Slider_t
{
    u8 m_pad00[0x31C];
    float m_flMax;   // 0x31C
    float m_flValue; // 0x320
};

struct TextLabel_t
{
    void** vtbl;
    u8 m_pad08[0x280];
    void* m_pTextBuffer; // 0x288
    u8 m_pad290[0x69];
    u8 m_bFlag1;         // 0x2F9
    u8 m_bFlag1Copy;     // 0x2FA
    u8 m_bFlag2;         // 0x2FB
    u8 m_bFlag2Copy;     // 0x2FC
};

struct VideoOptionsPanel_t
{
    u8 m_pad00[0x280];
    void* m_pSubPanel;    // 0x280
    u8 m_pad288[0x1B0];
    Slider_t* m_pSlider;  // 0x438
    void* m_pValueEntry;  // 0x440
    u8 m_pad448[0x68];
    TextLabel_t* m_pWarn; // 0x4B0
    u8 m_pad4B8[0x7A6 - 0x4B8];
    bool updating;
};

extern "C" void sub_1401E1300(SimpleString* dst, const char* src, size_t len);
extern "C" void sub_1404CA510(void* panel, void* keyValues);
extern "C" void sub_1404FEE10(void* buf, const char* text, int a, int b);
extern "C" void sub_140925080(void* outConVarRef, const char* name);
extern "C" void sub_14094DD90(Slider_t* slider, float value, bool notify);
extern "C" void sub_14117FCF0(void* ptr, size_t size);
extern "C" __declspec(noreturn) void sub_1411BABF4();
extern "C" void sub_1411C35F0(char* dst, size_t dstSize, const char* src);

extern "C" void* g_Global_14D40B388;
extern "C" void* g_Global_14D415040;
extern "C" int g_Global_14D4DCF8C;

struct PairSize_t
{
    size_t a;
    size_t b;
};
static const __m128i kEmptyStrMeta = { 0 };

inline void SimpleString::Destroy()
{
    if (m_Cap >= 16)
    {
        size_t sz = m_Cap + 1;
        char* p = m_Ptr;
        if (sz >= 0x1000)
        {
            char* base = ((char**)p)[-1];
            sz += 0x27;
            const uintptr_t backShift = (uintptr_t)p - (uintptr_t)base;
            if (backShift < 8 || backShift > 0x27)
            {
                sub_1411BABF4();
            }
            p = base;
        }
        sub_14117FCF0(p, sz);
    }
}

static inline void IntToString(SimpleString& out, int val, char* buf)
{
    char* end = buf + 21;
    char* p = end;
    if (val < 0)
    {
        unsigned int uval = 0u - (unsigned int)val;
        do
        {
            *--p = (char)('0' + (uval % 10));
            uval /= 10;
        } while (uval != 0);
        *--p = '-';
    }
    else
    {
        unsigned int uval = (unsigned int)val;
        do
        {
            *--p = (char)('0' + (uval % 10));
            uval /= 10;
        } while (uval != 0);
    }

    __m128i init = _mm_set_epi64x(15, 0);
    out.m_Buf[0] = '\0';
    _mm_storeu_si128((__m128i*)&out.m_Size, init);
    if (p != end)
        sub_1401E1300(&out, p, (size_t)(end - p));
}

struct ConVarRef_t
{
    void* m_pConVar;
    struct ConVar_t* m_pConVarState;
};

struct ConVar_t
{
    u8 m_pad00[0x58];
    const char* m_pszString;
};

// @decomp va=0x1409abe20 symbol=Func_1409ABE20 status=cleaned name=VideoOptionsPanel::vfunc_95 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Func_1409ABE20(VideoOptionsPanel_t* self, void* keyValues)
{
    using FnApply = void (*)(void*, void*);
    using FnSetStr = void (*)(void*, const char*);
    using FnLocalize = void (*)(void*, const char*, void*, void*, char*, int, void*);
    using FnSetInt = void (*)(void*, int);
    using FnSetShort = void (*)(void*, u16);
    using FnLookup = const char* (*)(void*, const char*);
    using FnGetShort = u16 (*)(void*, const char*);
    using FnNoArg = void (*)(void*);
    using FnTwoInt = void (*)(void*, int, int);

    sub_1404CA510(self, keyValues);
    ((FnApply)(*(void***)self->m_pSubPanel)[0x30 / 8])(self->m_pSubPanel, keyValues);

    Slider_t* slider = self->m_pSlider;
    slider->m_flMax = 300.0f;
    sub_14094DD90(slider, slider->m_flValue, true);
    sub_14094DD90(self->m_pSlider, 0.0f, true);

    union
    {
        struct
        {
            char buf[21];
            SimpleString str;
        } tmp;
        ConVarRef_t ref[2];
    } scratch;
    // Format integer string and destroy it before reusing the dead stack slot
    // for ConVarRef lookup (matches MSVC x64 stack slot reuse).
    IntToString(scratch.tmp.str, (int)self->m_pSlider->m_flValue, scratch.tmp.buf);
    const char* text = (scratch.tmp.str.m_Cap >= 16) ? scratch.tmp.str.m_Ptr : scratch.tmp.str.m_Buf;
    ((FnSetStr)(*(void***)self->m_pValueEntry)[0x778 / 8])(self->m_pValueEntry, text);
    scratch.tmp.str.Destroy();

    sub_140925080(scratch.ref, "gpu_vram_size_mb");

    char warnBuf[1024];
    void* loc = g_Global_14D415040;
    ((FnLocalize)(*(void***)loc)[0xA18 / 8])(
        loc, "#TEXTURE_STREAM_BUDGET_EXCEEDED_WARNING", nullptr, nullptr, warnBuf, sizeof(warnBuf), nullptr);

    int slot = g_Global_14D4DCF8C;
    sub_1411C35F0(warnBuf, sizeof(warnBuf), scratch.ref[slot].m_pConVarState->m_pszString);
    sub_1411C35F0(warnBuf, sizeof(warnBuf), "MB.");

    TextLabel_t* warn = self->m_pWarn;
    ((FnSetInt)warn->vtbl[0x130 / 8])(warn, 0);

    warn = self->m_pWarn;
    sub_1404FEE10(warn->m_pTextBuffer, warnBuf, 0, 0);

    void** warnVtbl = warn->vtbl;
    u16 sym;
    if (warnBuf[0] == '#')
    {
        void* localizer = g_Global_14D40B388;
        const char* found = ((FnLookup)(*(void***)localizer)[0x58 / 8])(localizer, warnBuf);
        sym = ((FnGetShort)warnVtbl[0x880 / 8])(warn, found);
    }
    else
    {
        sym = ((FnGetShort)warnVtbl[0x888 / 8])(warn, warnBuf);
    }
    ((FnSetShort)warnVtbl[0x800 / 8])(warn, sym);
    warn->m_bFlag1Copy = warn->m_bFlag1;
    warn->m_bFlag2Copy = warn->m_bFlag2;
    ((FnTwoInt)warn->vtbl[0x240 / 8])(warn, 0, 0);
    ((FnNoArg)warn->vtbl[0x28 / 8])(warn);
    ((FnNoArg)(*(void***)self->m_pWarn)[0x878 / 8])(self->m_pWarn);
}

extern "C" void UpdateWarning_1409AC350(VideoOptionsPanel_t*, bool);

// @decomp va=0x1409acbf0 symbol=VideoOptions_ValueChanged_1409ACBF0 status=cleaned name=VideoOptionsPanel::ValueChanged subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void VideoOptions_ValueChanged_1409ACBF0(VideoOptionsPanel_t* self)
{
    if (self->updating)
        return;
    self->updating = true;
    float value = self->m_pSlider->m_flValue;
    bool enabled = static_cast<unsigned>(value) != 0;
    char buffer[21];
    SimpleString str;
    IntToString(str, static_cast<int>(value), buffer);
    using SetText = void (*)(void*, const char*);
    void* entry = self->m_pValueEntry;
    const char* text = str.m_Cap >= 16 ? str.m_Ptr : str.m_Buf;
    reinterpret_cast<SetText>((*reinterpret_cast<void***>(entry))[0x778 / 8])(entry, text);
    str.Destroy();
    UpdateWarning_1409AC350(self, enabled);
    self->updating = false;
}


extern "C" unsigned long ParseUnsigned_1411ADE6C(const char*, char**, int);

static FORCEINLINE void FormatLimit(SimpleString& out, unsigned value, char* buffer)
{
    char* end = buffer + 21;
    char* p = end;
    do
    {
        *--p = static_cast<char>('0' + value % 10);
        value /= 10;
    } while (value);
    out.m_Buf[0] = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&out.m_Size), _mm_set_epi64x(15, 0));
    if (p != end)
        sub_1401E1300(&out, p, end - p);
}

// @decomp va=0x1407891b0 symbol=VideoOptions_TextChanged_1407891B0 status=cleaned name=VideoOptionsPanel::TextChanged subsys=client_entities
extern "C" DECOMP_NOINLINE void VideoOptions_TextChanged_1407891B0(void* panel)
{
    auto self = static_cast<VideoOptionsPanel_t*>(FindMenu_1407861B0(panel));
    if (self->updating)
        return;
    self->updating = true;
    using GetText = void (*)(void*, char*, int);
    char text[16];
    void* entry = self->m_pValueEntry;
    reinterpret_cast<GetText>((*reinterpret_cast<void***>(entry))[0x790 / 8])(entry, text, sizeof(text));
    unsigned value = ParseUnsigned_1411ADE6C(text, nullptr, 10);
    unsigned limit = static_cast<unsigned>(self->m_pSlider->m_flMax);
    if (value > limit)
    {
        value = limit;
        char buffer[21];
        SimpleString str;
        FormatLimit(str, limit, buffer);
        using SetText = void (*)(void*, const char*);
        entry = self->m_pValueEntry;
        const char* corrected = str.m_Cap >= 16 ? str.m_Ptr : str.m_Buf;
        reinterpret_cast<SetText>((*reinterpret_cast<void***>(entry))[0x778 / 8])(entry, corrected);
        str.Destroy();
    }
    UpdateWarning_1409AC350(self, value != 0);
    sub_14094DD90(self->m_pSlider, static_cast<float>(value), false);
    self->updating = false;
}
