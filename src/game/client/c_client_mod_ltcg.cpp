// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <new>
#include "mathlib/vmatrix.h"

// --- Merged from sc6_hud_message_ctor.cpp ---
namespace src_m0 {
// CHudMessage constructor registering message, animation, and variable maps.

namespace
{
struct Allocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[47];
        void (*SetParent)(Panel*, void*);
    } const* methods;
};

struct HudMessage
{
    const void* methods;           // +0x00
    byte enabled;                  // +0x08
    byte reserved[3];              // +0x09
    int flags;                     // +0x0C
    int handle;                    // +0x10
    int pad14;                     // +0x14
    const char* name;              // +0x18
    u16 state;                     // +0x20
    byte pad22[6];                 // +0x22
    void* data[3];                 // +0x28
    int count;                     // +0x40
    int pad44;                     // +0x44
    void* owner;                   // +0x48
    Panel panel;                   // +0x50
    byte pad58[0x270];             // +0x58
    const void* iface;             // +0x2C8
    byte pad2D0[0x210];            // +0x2D0
    void* mem;                     // +0x4E0
    s64 allocCount;                // +0x4E8
    s64 growSize;                  // +0x4F0
    s32 vecSize;                   // +0x4F8
};

using Factory = void* (*)();
struct MessageMap
{
    byte reserved[0x28];
    MessageMap* base;
    Factory factory;
};
struct AnimationMap
{
    byte reserved[0x20];
    AnimationMap* base;
    Factory factory;
};
struct VariableMap
{
    byte reserved[0x28];
    VariableMap* base;
    byte reserved2[0x40];
    Factory factory;
};
struct ClientMode
{
    struct Methods
    {
        void* slots[9];
        Panel* (*GetViewport)(ClientMode*);
    }* methods;
};

extern "C" Allocator* g_Global_14D40B538;
extern "C" Allocator* sub_140462930();
extern "C" char g_Global_1413FEDD0[];
extern "C" char g_Global_141429540[];
extern "C" char g_Global_1414280A0[];
extern "C" char g_Global_141426000[];
extern "C" void* g_Global_14D474DF8;
extern "C" ClientMode* g_Global_167F508D8;
extern "C" byte g_Global_1696E26EF;
extern "C" byte g_Global_1696DE4A4;
extern "C" byte g_Global_1696DE4B8;
extern "C" void g_Global_1407257E0();
extern "C" void sub_1404C1920(Panel*, void*, const char*);
extern "C" void* sub_1404D4770();
extern "C" MessageMap* sub_1404D4190(void*, const char*);
extern "C" void* sub_140489E10();
extern "C" AnimationMap* sub_140489AF0(void*, const char*);
extern "C" void* sub_1404D4800();
extern "C" VariableMap* sub_1404D4540(void*, const char*);
extern "C" void sub_140728530(HudMessage*);

static FORCEINLINE Allocator* GetAlloc()
{
    if (!g_Global_14D40B538)
        g_Global_14D40B538 = sub_140462930();
    return g_Global_14D40B538;
}
}

// @decomp va=0x140725900 symbol=CHudMessage_Ctor_140725900 status=cleaned name=CHudMessage::CHudMessage subsys=client_entities
extern "C" DECOMP_NOINLINE HudMessage* CHudMessage_Ctor_140725900(HudMessage* self)
{
    const char* name = "CHudMessage";
    self->methods = g_Global_1413FEDD0;
    self->data[0] = nullptr;
    self->data[1] = nullptr;
    self->data[2] = nullptr;
    self->count = 0;
    self->owner = nullptr;
    self->enabled = false;
    self->flags = 0;
    self->name = name;
    self->handle = -1;
    self->state = 0;
    sub_1404C1920(&self->panel, nullptr, "HudMessage");
    self->methods = g_Global_141429540;
    self->panel.methods = reinterpret_cast<const Panel::Methods*>(g_Global_1414280A0);
    self->iface = g_Global_141426000;
    if (!g_Global_1696E26EF)
    {
        g_Global_1696E26EF = 1;
        MessageMap* entry = sub_1404D4190(sub_1404D4770(), name);
        entry->factory = reinterpret_cast<Factory>(g_Global_1407257E0);
        entry->base = sub_1404D4190(sub_1404D4770(), "vgui::Panel");
    }
    if (!g_Global_1696DE4A4)
    {
        g_Global_1696DE4A4 = 1;
        AnimationMap* entry = sub_140489AF0(sub_140489E10(), name);
        entry->factory = reinterpret_cast<Factory>(g_Global_1407257E0);
        entry->base = sub_140489AF0(sub_140489E10(), "vgui::Panel");
    }
    if (!g_Global_1696DE4B8)
    {
        g_Global_1696DE4B8 = 1;
        VariableMap* entry = sub_1404D4540(sub_1404D4800(), name);
        entry->factory = reinterpret_cast<Factory>(g_Global_1407257E0);
        entry->base = sub_1404D4540(sub_1404D4800(), "vgui::Panel");
    }
    self->mem = nullptr;
    self->allocCount = 0;
    self->growSize = 0;
    self->vecSize = 0;
    ClientMode* mode = g_Global_167F508D8;
    Panel* viewport = mode->methods->GetViewport(mode);
    const Panel::Methods* methods = self->panel.methods;
    if (viewport)
        methods->SetParent(&self->panel, viewport->methods->Handle(viewport));
    else
        methods->SetParent(&self->panel, nullptr);
    if (!g_Global_14D474DF8)
        g_Global_14D474DF8 = &self->iface;
    sub_140728530(self);
    self->vecSize = 0;
    if (self->growSize >= 0)
    {
        if (self->mem)
        {
            GetAlloc()->Free(self->mem);
            self->mem = nullptr;
        }
        self->allocCount = 0;
    }
    return self;
}
} // namespace src_m0

// --- Merged from zq2c_add_observer.cpp ---
namespace src_m1 {
// Add an observer to a registered client object.

namespace
{
static FORCEINLINE s64 AllocationSize(s64 value)
{
    return _mm_cvtsi128_si64(_mm_cvtsi64_si128(value));
}

struct IMemAlloc
{
    virtual void  Reserved0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  Reserved2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  Reserved4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)Memory()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)Memory()->Alloc(nBytes);
        }
    }

};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE s32 AddToTail()
    {
        s32 elem = m_Size;
        s64 need = AllocationSize((s64)(elem + 1)) - AllocationSize(m_Memory.m_nAllocationCount);
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        ++m_Size;
        return elem;
    }
};

struct Registration
{
    byte reserved[0x10];
    CUtlVector<void*> observers;
};

struct Node
{
    int left, right;
    byte reserved[8];
    void* key;
    Registration* registration;
};

extern "C"
{
    extern bool (*g_Less_142323380)(void* const*, void* const*);
    extern Node* g_Nodes_142323388;
    extern int g_Root_1423233A0;
}

static DECOMP_NOINLINE Node* TreeLinks_140901340(void*, int index)
{
    static Node nil = {-1, -1};
    return index == -1 ? &nil : &g_Nodes_142323388[index];
}

}

// @decomp va=0x1408aca20 symbol=AddClientObserver_1408ACA20 status=cleaned name=AddClientObserver subsys=client_entities
extern "C" DECOMP_NOINLINE void AddClientObserver_1408ACA20(void*, void* key, void* observer)
{
    if (!key)
        return;
    alignas(16) void* lookup = key;
    int index = g_Root_1423233A0;
    if (index == -1)
        return;
    ptrdiff_t previous;
    do
    {
        previous = index;
        if (g_Less_142323380(&lookup, &g_Nodes_142323388[index].key))
        {
            index = TreeLinks_140901340(nullptr, index)->left;
            continue;
        }
        if (!g_Less_142323380(&g_Nodes_142323388[previous].key, &lookup))
            goto found;
        index = TreeLinks_140901340(nullptr, index)->right;
    } while (index != -1);
    return;

found:
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(index)) != -1)
    {
        Registration* registration = g_Nodes_142323388[previous].registration;
        auto& vector = registration->observers;
        int found = -1;
        for (int i = 0; i < vector.m_Size; ++i)
        {
            if (vector.m_Memory.m_pMemory[i] == observer)
            {
                found = i;
                break;
            }
        }
        if (found >= 0)
            return;
        const int slot = vector.AddToTail();
        vector.m_Memory.m_pMemory[slot] = observer;
    }
}
} // namespace src_m1

// --- Merged from zq2c_attachment.cpp ---
namespace src_m2 {
namespace
{
struct IClientUnknownVtbl
{
    u8 m_pad00[0x40];
    const Vector* (*GetAbsOrigin)(void* self);
    const Vector* (*GetAbsAngles)(void* self);
    u8 m_pad50[0x120];
    void (*ComputeOriginAngles)(void* self, Vector* origin, Vector* angles);
};

struct IClientUnknown
{
    IClientUnknownVtbl* vtbl;
};

static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

extern "C" const __m128i g_QuadrantParity_1415BCD60;
extern "C" const __m128i g_QuadrantSign_1415BCDB0;
extern "C" const __m128 g_AngleScale_1415BD260;
extern "C" const __m128 g_QuarterTurnScale_1415BDA30;
extern "C" const __m128 g_Sine0_1415BDD80;
extern "C" const __m128 g_Sine1_1415BD320;
extern "C" const __m128 g_Sine2_1415BDE10;
extern "C" const __m128 g_Sine3_1415BD560;
extern "C" const __m128 g_Cosine0_1415BD220;
extern "C" const __m128 g_Cosine1_1415BDD90;
extern "C" const __m128 g_Cosine2_1415BD3C0;
extern "C" const __m128 g_Cosine3_1415BDDE0;
extern "C" const __m128 g_One_141312BB0;
extern "C" const __m128 g_MatrixSigns0_141312BE0;
extern "C" const __m128 g_MatrixSigns1_141312C30;

static DECOMP_NOINLINE void AngleMatrix_14042CFC0(const Vector* angles, matrix3x4_t* matrix)
{
    __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(angles)));
    __m128 degrees = _mm_movelh_ps(xy, _mm_load_ss(&angles->z));
    __m128 turns = _mm_mul_ps(_mm_mul_ps(degrees, g_AngleScale_1415BD260), g_QuarterTurnScale_1415BDA30);
    __m128i nearest = _mm_cvtps_epi32(turns);
    __m128i sinSign = _mm_slli_epi32(_mm_and_si128(nearest, g_QuadrantSign_1415BCDB0), 30);
    __m128i cosSign = _mm_slli_epi32(_mm_and_si128(_mm_add_epi32(nearest, g_QuadrantParity_1415BCD60),
                                                  g_QuadrantSign_1415BCDB0), 30);
    __m128 mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(nearest, g_QuadrantParity_1415BCD60),
                                                  _mm_setzero_si128()));
    __m128 offset = _mm_sub_ps(turns, _mm_cvtepi32_ps(nearest));
    __m128 square = _mm_mul_ps(offset, offset);
    __m128 sin = _mm_add_ps(_mm_mul_ps(g_Sine0_1415BDD80, square), g_Sine1_1415BD320);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine2_1415BDE10);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine3_1415BD560);
    sin = _mm_add_ps(_mm_mul_ps(sin, offset), offset);
    __m128 cos = _mm_add_ps(_mm_mul_ps(g_Cosine0_1415BD220, square), g_Cosine1_1415BDD90);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine2_1415BD3C0);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine3_1415BDDE0);
    cos = _mm_sub_ps(g_One_141312BB0, _mm_sub_ps(square, _mm_mul_ps(cos, square)));
    __m128 sine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(mask, sin), _mm_andnot_ps(mask, cos)), _mm_castsi128_ps(sinSign));
    __m128 cosine = _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(mask, sin), _mm_and_ps(mask, cos)), _mm_castsi128_ps(cosSign));

    __m128 pitchRoll = _mm_shuffle_ps(sine, cosine, 0x88);
    __m128 axes = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(pitchRoll), 0x82));
    __m128 high = _mm_movehl_ps(cosine, sine);
    __m128 factors = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x63));
    __m128 diagonals = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x49)),
                                  g_MatrixSigns0_141312BE0);
    __m128 sineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sine), 0x55));
    __m128 cosineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(cosine), 0x55));
    __m128 products = _mm_mul_ps(axes, factors);
    _mm_storeu_ps(matrix->m_flMatVal[0], _mm_sub_ps(_mm_mul_ps(cosineYaw, products), _mm_mul_ps(sineYaw, diagonals)));
    _mm_storeu_ps(matrix->m_flMatVal[1], _mm_add_ps(_mm_mul_ps(cosineYaw, diagonals), _mm_mul_ps(sineYaw, products)));
    __m128 last = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(axes), 0x4e));
    _mm_storeu_ps(matrix->m_flMatVal[2], _mm_xor_ps(_mm_mul_ps(last, factors), g_MatrixSigns1_141312C30));
}

// Callee stub for the matrix-to-angles conversion.
static DECOMP_NOINLINE void MatrixAngles_14042AAA0(const matrix3x4_t* matrix, Vector* angles)
{
    angles->x = matrix->m_flMatVal[0][0];
}

struct Attachment { int index; Vector origin, angles; };
struct Entity { byte reserved[0xd8]; Attachment* attachment; };
struct Globals { byte reserved[0x10]; float curtime; };
extern "C" Globals* g_Globals_14171F448;
}

extern "C" __declspec(dllexport) void KeepAttachmentHelpers(Vector* a, matrix3x4_t* m)
{
    AngleMatrix_14042CFC0(a, m);
    MatrixAngles_14042AAA0(m, a);
}

// @decomp va=0x14061b1a0 symbol=UpdateAttachment_14061B1A0 status=cleaned name=UpdateAttachment subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateAttachment_14061B1A0(Entity* self, matrix3x4_t* parent, Vector* origin, float deadline, Vector* angles)
{
    if (deadline < g_Globals_14171F448->curtime)
    {
        Vector result;
        alignas(16) matrix3x4_t local;
        AngleMatrix_14042CFC0(angles, &local);
        local.m_flMatVal[0][3] = origin->x;
        local.m_flMatVal[1][3] = origin->y;
        local.m_flMatVal[2][3] = origin->z;
        __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
        __m128 i = LoadRow(parent->m_flMatVal[0]);
        __m128 j = LoadRow(parent->m_flMatVal[1]);
        __m128 k = LoadRow(parent->m_flMatVal[2]);
        __m128 a = LoadRow(local.m_flMatVal[0]);
        __m128 b = LoadRow(local.m_flMatVal[1]);
        __m128 c = LoadRow(local.m_flMatVal[2]);
        __m128 row0 = MultiplyRow(i, a, b, c, mask);
        __m128 row1 = MultiplyRow(j, a, b, c, mask);
        __m128 row2 = MultiplyRow(k, a, b, c, mask);
        _mm_store_ps(local.m_flMatVal[0], row0);
        _mm_store_ps(local.m_flMatVal[1], row1);
        _mm_store_ps(local.m_flMatVal[2], row2);
        MatrixAngles_14042AAA0(&local, &result);
        auto* target = self->attachment;
        target->origin.x = _mm_cvtss_f32(_mm_shuffle_ps(row0, row0, 255));
        target->origin.y = _mm_cvtss_f32(_mm_shuffle_ps(row1, row1, 255));
        target->origin.z = _mm_cvtss_f32(_mm_shuffle_ps(row2, row2, 255));
        auto& output = self->attachment->angles;
        output.x = result.x;
        output.y = result.y;
        output.z = result.z;
    }
}

// @decomp va=0x14067ad00 symbol=Player_GetMatrix_14067AD00 status=cleaned name=C_Player::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE matrix3x4_t* Player_GetMatrix_14067AD00(u8* self)
{
    IClientUnknown* unk = reinterpret_cast<IClientUnknown*>(self - 0x10);
    const Vector& originIn = *unk->vtbl->GetAbsOrigin(unk);
    Vector origin{originIn.x, originIn.y, originIn.z};
    const Vector& anglesIn = *unk->vtbl->GetAbsAngles(unk);
    Vector angles{anglesIn.x, anglesIn.y, anglesIn.z};
    unk->vtbl->ComputeOriginAngles(unk, &origin, &angles);

    matrix3x4_t* mat = reinterpret_cast<matrix3x4_t*>(self + 0x18D0);
    AngleMatrix_14042CFC0(&angles, mat);
    mat->m_flMatVal[0][3] = origin.x;
    mat->m_flMatVal[1][3] = origin.y;
    mat->m_flMatVal[2][3] = origin.z;
    return mat;
}
} // namespace src_m2

// --- Merged from zq2c_basemod.cpp ---
namespace src_m3 {
namespace
{
struct Color
{
    byte r, g, b, a;
    Color() : r(0), g(0), b(0), a(0) {}
};
struct Scheme
{
    virtual void Reserved() = 0;
    virtual const char* Read(const char*) = 0;
    virtual void GetBorder() = 0;
    virtual int GetFont(const char*, bool) = 0;
    virtual void GetFontName() = 0;
    virtual Color GetColor(const char*, Color) = 0;
};
struct SchemeManager
{
    struct Methods
    {
        void* reserved[11];
        int (*Scale)(SchemeManager*, int);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* reserved[40];
        void (*SetTextureFile)(Surface*, int, const char*, int, bool);
        void* pad[11];
        int (*CreateTexture)(Surface*, bool);
    }* methods;
};
extern "C" SchemeManager* g_Schemes_14D40B3A8;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" int ParseInt_1411ADD80(const char*);

static FORCEINLINE int Scaled(Scheme* scheme, const char* name)
{
    SchemeManager* manager = g_Schemes_14D40B3A8;
    auto* methods = manager->methods;
    return methods->Scale(manager, ParseInt_1411ADD80(scheme->Read(name)));
}

struct BasePanel
{
    struct Methods
    {
        void* reserved[66];
        void (*SetBackground)(BasePanel*, Color);
        void* pad[12];
        void (*SetPaintBackground)(BasePanel*, bool);
    }* methods;
    byte pad[0x2cd];
    bool dirty;
    byte pad2[0x12];
    int logoWidthActual, logoHeightActual;
    byte pad3[0x14];
    int font;
    byte pad4[0x5c];
    int texture;
    byte pad5[0x40];
    int logoX, logoY, logoWidth, logoHeight;
};
struct Engine
{
    struct Methods
    {
        void* reserved[312];
        void (*BackgroundName)(Engine*, char*, int);
    }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" void ApplyBase_1404C98C0(BasePanel*, Scheme*);
extern "C" void UpdateLogo_14092B8C0(BasePanel*);
}

// @decomp va=0x14092c640 symbol=BaseModApplyScheme_14092C640 status=cleaned name=BaseModUI::CBaseModPanel::ApplySchemeSettings subsys=client_entities
extern "C" void BaseModApplyScheme_14092C640(BasePanel* panel, Scheme* scheme)
{
    ApplyBase_1404C98C0(panel, scheme);
    panel->methods->SetPaintBackground(panel, true);
    panel->font = scheme->GetFont("DefaultSystemUI", true);
    auto* methods = panel->methods;
    methods->SetBackground(panel, scheme->GetColor("Blank", Color()));
    char path[260];
    g_Engine_14D415040->methods->BackgroundName(g_Engine_14D415040, path, sizeof(path));
    int texture = g_Surface_14D40B3B0->methods->CreateTexture(g_Surface_14D40B3B0, false);
    panel->texture = texture;
    g_Surface_14D40B3B0->methods->SetTextureFile(g_Surface_14D40B3B0, texture, path, 1, false);
    panel->logoX = Scaled(scheme, "Logo.X");
    panel->logoY = Scaled(scheme, "Logo.Y");
    panel->logoWidth = Scaled(scheme, "Logo.Width");
    panel->logoHeight = Scaled(scheme, "Logo.Height");
    panel->dirty = true;
    panel->logoWidthActual = panel->logoHeightActual = 0;
    UpdateLogo_14092B8C0(panel);
}
} // namespace src_m3

// --- Merged from zq2c_cached.cpp ---
namespace src_m4 {
namespace
{
struct Node { u16 left, right, parent, tag; int key; };
struct Table
{
    void* reserved;
    Node* nodes;
    byte pad[16];
    u16 root;
    byte pad2[14];
    bool insensitive;
    u16 hash;
    const char* search;
};

union Lock { struct { volatile long lock, thread; }; s64 state; };
struct Dictionary
{
    byte reserved[0x20];
    Table table;
    byte reserved2[0x20];
    Lock mutex;
};
struct Manager { byte pad[0x100]; Dictionary* dictionary; };
struct Names
{
    struct Methods
    {
        void* reserved[4];
        int (*Count)(Names*);
        void* reserved2[5];
        const char* (*Get)(Names*, int);
    }* methods;
};
extern "C" {
extern Manager* g_ParticleManager_14D4E6D68;
extern Names* g_Names_14D414768;
void* GetPrecachedDef_140B1AFC0(void*, int);
void ScriptError_1408DDB70(const char*, ...);
__declspec(dllimport) unsigned long GetCurrentThreadId();
void WaitForLock_1404630A0(volatile long*);
void* GetDefinition_140B1C8A0(Dictionary*, u16);
u16 HashFold_140472550(const char*);
u16 Hash_140472500(const char*);
bool Less_14047FF00(Table*, const int*, const int*);
Node* RBTree_Links_140481fc0(Table*, u16);
}

// Callee stub for the particle creation path.
static DECOMP_NOINLINE void* CreateParticle_140735060(void*, void* def, void* params, int, int index)
{
    return index < 0 ? def : params;
}
}

extern "C" __declspec(dllexport) void* KeepCreateParticle(void* def, void* params, int index)
{
    return CreateParticle_140735060(nullptr, def, params, 0, index);
}

// @decomp va=0x140735300 symbol=CreatePrecachedParticle_140735300 status=cleaned name=CreatePrecachedParticle subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreatePrecachedParticle_140735300(void* self, int id, void* params, int flags, int index)
{
    void* def = GetPrecachedDef_140B1AFC0(self, id);
    if (!def)
    {
        const char* name = id < g_Names_14D414768->methods->Count(g_Names_14D414768)
            ? g_Names_14D414768->methods->Get(g_Names_14D414768, id) : "";
        const char* error = "error";
        ScriptError_1408DDB70("Attempted to create unknown particle system type \"%s\"!\n", !*name ? error : name);

        // Look up the fallback effect under the dictionary lock.
        Dictionary* dict = g_ParticleManager_14D4E6D68->dictionary;
        auto* mutex = &dict->mutex;
        if (!(mutex->lock & 0x10000) && !_InterlockedCompareExchange(&mutex->lock, 0x10000, 0))
            mutex->thread = GetCurrentThreadId();
        else
            WaitForLock_1404630A0(&mutex->lock);

        Table& table = dict->table;
        table.search = error;
        static_cast<volatile Table&>(table).hash = table.insensitive ? HashFold_140472550(error) : Hash_140472500(error);
        u16 entry = static_cast<volatile Table&>(table).root;
        index = -1;
        while (entry != 0xffff)
        {
            Node& node = table.nodes[entry];
            if (Less_14047FF00(&table, &index, &node.key))
                entry = RBTree_Links_140481fc0(&table, entry)->left;
            else if (Less_14047FF00(&table, &node.key, &index))
                entry = RBTree_Links_140481fc0(&table, entry)->right;
            else
                break;
        }
        table.search = nullptr;
        table.hash = 0;
        mutex->state = 0;
        def = entry == 0xffff ? nullptr : GetDefinition_140B1C8A0(dict, entry);
    }
    return CreateParticle_140735060(self, def, params, flags, -1);
}
} // namespace src_m4

// --- Merged from zq2c_client_group.cpp ---
namespace src_m5 {
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
struct Entry
{
    byte data[12];
    u32 first, second;
    u16 state, owner;
    u16 previous, next;
};
struct Pool
{
    Entry* data;
    s64 capacity;
    s64 grow;
    byte pad[0x38];
    u16 free, count;
    int allocated;
    Entry* entries;
    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nAllocationCount;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        _ReadBarrier();
        Entry* memory = data;
        if (memory)
        {
            Allocator* allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(g_MemAlloc_14D40B538))));
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                nNew = capacity;
                memory = data;
                g_MemAlloc_14D40B538 = allocator;
            }
            data = static_cast<Entry*>(allocator->Reallocate(memory, nNew * sizeof(Entry)));
        }
        else
        {
            size_t bytes = nNew * sizeof(Entry);
            Allocator* allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(g_MemAlloc_14D40B538))));
            if (!allocator)
                g_MemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
            data = static_cast<Entry*>(allocator->Allocate(bytes));
        }
    }
};
}

extern "C" int full_1696CDA88;
extern "C" int failed_1696D04F8;

// @decomp va=0x14069b540 symbol=AllocateGroup_14069B540 status=cleaned name=AllocateGroup subsys=client_entities
extern "C" u16 AllocateGroup_14069B540(Pool* self)
{
    u16 index;
    if (self->free == 0xffff)
    {
        int next = self->allocated;
        if (u16(next) != next || u16(next) == 0xffff)
        {
            if (full_1696CDA88 < 10)
                ++full_1696CDA88;
            return 0xffff;
        }
        if (self->allocated == self->capacity)
        {
            self->EnsureCapacity(self->capacity + 1);
            self->entries = self->data;
            if (self->allocated >= self->capacity)
            {
                if (failed_1696D04F8 < 10)
                    ++failed_1696D04F8;
                return 0xffff;
            }
        }
        index = u16(self->allocated++);
    }
    else
    {
        index = self->free;
        self->free = self->data[self->free].next;
    }
    self->data[index].previous = index;
    self->data[index].next = index;
    ++self->count;
    Entry& entry = self->data[index];
    entry.first = entry.second = 0;
    entry.state = 0;
    entry.owner = 0xffff;
    return index;
}
} // namespace src_m5

// --- Merged from zq2c_close_windows.cpp ---
namespace src_m6 {
namespace
{
struct Panel;
struct Flyout;
struct Registry;
struct Surface;
struct VideoSystem;
struct PanelMethods
{
    void* pad00[0x860 / 8];
    void (*Close)(Panel*);
};
struct FlyoutMethods
{
    void* pad00[0x138 / 8];
    bool (*IsOpen)(Flyout*);
};
struct RegistryMethods
{
    void* pad00[0x98 / 8];
    void* (*Find)(Registry*, int64);
};
struct SurfaceMethods
{
    void* pad00[0x270 / 8];
    Panel* (*ResolvePanel)(Surface*, void*, const char*);
};
struct VideoMethods
{
    void* pad00[0x48 / 8];
    void (*Destroy)(VideoSystem*, uint16);
};
struct Panel
{
    PanelMethods* methods;
    byte pad008[0x41c - 8];
    int kind;
};
struct Flyout { FlyoutMethods* methods; };
struct Registry { RegistryMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct VideoSystem { VideoMethods* methods; };
struct GameUI
{
    byte pad000[0x2dc];
    uint16 video;
    byte pad2de[0x2fc - 0x2de];
    bool videoUnavailable;
    byte pad2fd[0x308 - 0x2fd];
    int64 handles[5];
    byte pad330[8];
    int current;
    byte pad33c[4];
    int kind4Index;
    int kind5Index;
    byte pad348[16];
    float videoStart;
    int activeCount;
    bool showOnResume;
    byte pad361[0x378 - 0x361];
    bool suppressBackground;
    bool showLoading;
    byte pad37a;
    bool closing;
};

extern "C" Flyout* g_ActiveFlyout_14D4DCFD8;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" VideoSystem* g_VideoSystem_14D40B2F0;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" void CloseFlyout_14093BD40(Flyout*, Panel*);
extern "C" Panel* OpenGameUIWindow(GameUI*, const int*, void*, bool);
static DECOMP_NOINLINE Panel* FindUIWindow_14092AA60(GameUI* ui, const int* kind, void* parent, bool active, void*)
{
    return OpenGameUIWindow(ui, kind, parent, active);
}
extern "C" void SetWindowOpacity_14094B340(Panel*, float);

static FORCEINLINE Panel* PanelForHandle(int64 handle)
{
    if (handle == -1)
        return nullptr;
    void* panel = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle);
    if (!panel)
        return nullptr;
    return g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, panel, g_ClientModule_167F4FAF0);
}
}

extern "C" __declspec(dllexport) Panel* DispatchOpenGameUIWindow(GameUI* ui, const int* kind, void* parent, bool active, void* params)
{
    return FindUIWindow_14092AA60(ui, kind, parent, active, params);
}

// @decomp va=0x14092bd90 symbol=GameUI_CloseWindows status=cleaned name=GameUI::CloseWindows subsys=client_entities
extern "C" void GameUI_CloseWindows(GameUI* ui, void*, bool showLoading)
{
    const bool wasClosing = ui->closing;
    ui->closing = true;
    const int empty = 0;
    if (Flyout* flyout = g_ActiveFlyout_14D4DCFD8)
    {
        if (flyout->methods->IsOpen(flyout))
        {
            Flyout* active = g_ActiveFlyout_14D4DCFD8;
            g_ActiveFlyout_14D4DCFD8 = nullptr;
            CloseFlyout_14093BD40(active, nullptr);
        }
    }
    int64* handle = ui->handles;
    for (uint64 remaining = 4; remaining; --remaining, ++handle)
    {
        if (Panel* panel = PanelForHandle(*handle))
        {
            switch (panel->kind)
            {
            case 4:
                ui->kind4Index = empty;
                break;
            case 5:
                ui->kind5Index = empty;
                break;
            case 1:
                goto close;
            default:
            close:
                panel->methods->Close(panel);
                *handle = -1;
                break;
            }
        }
    }
    ui->current = empty;
    new (&ui->closing) bool(wasClosing);
    const uint16 video = ui->video;
    ui->showOnResume = false;
    if (video != 0xffff)
    {
        VideoSystem* system = g_VideoSystem_14D40B2F0;
        ui->video = 0xffff;
        system->methods->Destroy(system, video);
    }
    ui->videoUnavailable = false;
    ui->videoStart = -1.0f;
    ui->activeCount = empty;
    ui->showLoading = showLoading;
    if (showLoading)
    {
        const int kind = 2;
        if (Panel* window = FindUIWindow_14092AA60(ui, &kind, nullptr, true, nullptr))
        {
            SetWindowOpacity_14094B340(window, 0.0f);
        }
    }
    ui->suppressBackground = true;
}
} // namespace src_m6

// --- Merged from zq2c_focus.cpp ---
namespace src_m7 {
namespace {
struct Key;
struct Frame;
struct PanelSurface;
struct Methods {
    void* (*GetVPanel)(Frame*);
    void* pad08[(0xc0 - 8) / 8];
    const char* (*GetName)(Frame*);
    void* padc8[(0x5d8 - 0xc8) / 8];
    void (*RequestFocus)(Frame*);
    void* pad5e0[(0x9f8 - 0x5e0) / 8];
    void (*MapEntityName)(Frame*, const char*, char*);
};
struct Frame {
    Methods* methods;
    byte pad008[0x3b8 - 8];
    Frame* focusOverride;
    byte pad3c0[0x6e8 - 0x3c0];
    Key* settings;
};
struct SurfaceMethods {
    void* pad00[0x108 / 8];
    int (*GetChildCount)(PanelSurface*, void*);
    void* (*GetChild)(PanelSurface*, void*, int);
    void* pad118[(0x270 - 0x118) / 8];
    Frame* (*ResolvePanel)(PanelSurface*, void*, const char*);
};
struct PanelSurface { SurfaceMethods* methods; };
struct FormattedString {
    void* methods;
    byte flags;
    char text[256];
    uint64 length;
    uint64 extra;
};

extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" void Frame_NavigateToDefault_1404A4F10(Frame*);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" FormattedString* Format_140222110(FormattedString*, const char*, ...);
// Callee stub for entity navigation.
static DECOMP_NOINLINE void BaseModUI_NavigateToEntity_14092A1A0(Frame*, const char* name)
{
    static volatile char first;
    first = *name;
}
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE int ChildCount(Frame* frame) {
    PanelSurface* surface = g_PanelSurface_14D40B358;
    if (surface) {
        SurfaceMethods* methods = surface->methods;
        auto* dispatch = reinterpret_cast<Methods*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)frame->methods)));
        void* panel = dispatch->GetVPanel(frame);
        return methods->GetChildCount(surface, reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)panel))));
    }
    return 0;
}
}

extern "C" __declspec(dllexport) void KeepEntityNavigation(Frame* frame, const char* name)
{
    BaseModUI_NavigateToEntity_14092A1A0(frame, name);
}

// @decomp va=0x140928140 symbol=BaseModFrame_FocusDefault status=cleaned name=shared_vfunc_928140 subsys=client_entities
extern "C" void BaseModFrame_FocusDefault(Frame* frame) {
    Frame_NavigateToDefault_1404A4F10(frame);
    {
        char mappedName[288];
        const char* entity = GetString_140474AE0(frame->settings, "default/entity", nullptr);
        if (entity) {
            frame->methods->MapEntityName(frame, entity, mappedName);
            BaseModUI_NavigateToEntity_14092A1A0(frame, mappedName);
        }
    }
    const char* control = GetString_140474AE0(frame->settings, "default/control", nullptr);
    if (control) {
        FormattedString path;
        const char* setting = Format_140222110(&path, "controls/%s/name", control)->text;
        const char* name = GetString_140474AE0(frame->settings, setting, control);
        for (int index = 0; index < ChildCount(frame); ++index) {
            PanelSurface* surface = g_PanelSurface_14D40B358;
            SurfaceMethods* methods = surface->methods;
            void* handle = methods->GetChild(surface, frame->methods->GetVPanel(frame), index);
            Frame* child = methods->ResolvePanel(surface, handle, g_ClientModule_167F4FAF0);
            if (child && Compare_140466D30(child->methods->GetName(child), name) == 0) {
                Frame* focus = frame->focusOverride;
                if (focus)
                    focus->methods->RequestFocus(focus);
                else
                    child->methods->RequestFocus(child);
                break;
            }
        }
    }
}
} // namespace src_m7
