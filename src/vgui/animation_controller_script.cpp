// @decomp-ltcg
// VGUI AnimationController script loading and command parsing.
#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"
#include "tier1/stricmp.h"
#include "tier1/utlmemory.h"
#include <cassert>
#include <climits>
#include <new>
#include <stdlib.h>
#include <string.h>

struct IScheme_AP;
struct ISchemeVtbl_AP
{
    void* pad00[5];
    struct Color_AP { u8 r, g, b, a; };
    Color_AP* (__fastcall *GetColor)(IScheme_AP* self, Color_AP* out, const char* colorName, Color_AP defaultColor); // +0x28
};
struct IScheme_AP { ISchemeVtbl_AP* vtbl; };

struct ISchemeMgr_AP;
struct ISchemeMgrVtbl_AP
{
    void* pad00[9];
    IScheme_AP* (__fastcall *GetIScheme)(ISchemeMgr_AP* self, u32 scheme); // +0x48
    void* pad50[5];
    int (__fastcall *GetProportionalScaledValueEx)(ISchemeMgr_AP* self, u32 scheme, int normalizedValue); // +0x78
};
struct ISchemeMgr_AP { ISchemeMgrVtbl_AP* vtbl; };

struct Panel_AP;
struct PanelVtbl_AP
{
    void* pad00[26];
    u32 (__fastcall *GetScheme)(Panel_AP* self);     // +0xd0
    bool (__fastcall *IsProportional)(Panel_AP* self); // +0xd8
};
struct Panel_AP { PanelVtbl_AP* vtbl; };

struct AnimValue_AP
{
    float a;
    float b;
    float c;
    float d;
};

struct AnimCmd_AP
{
    s32 cmdType;         // +0x00
    struct Position {
        u16 target;
        u16 var;
        AnimValue_AP start;
        s32 interpolator;
        float interpParam;
        float startTime;
        float duration;
        bool relative;
        u16 symbol;
        s32 anchor;
    } position;
};
static_assert(sizeof(AnimCmd_AP) == 0x30, "Command size");
static_assert(offsetof(AnimCmd_AP::Position, relative) == 0x24, "Relative position");
struct AnimCmdVec_AP
{
    AnimCmd_AP* m_pMemory; // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;       // +0x10
    s32 m_Size;            // +0x18
    s32 _pad1c;
};

struct AnimSequence_AP
{
    u16 name;              // +0x00
    u16 pad02;
    float duration;        // +0x04
    AnimCmdVec_AP cmdList; // +0x08 (size 0x20)
};                         // total 0x28 bytes

struct AnimSeqVec_AP
{
    AnimSequence_AP* m_pMemory; // +0x00
    s64 m_nAllocationCount;     // +0x08
    s64 m_nGrowSize;            // +0x10
    s32 m_Size;                 // +0x18
    s32 _pad1c;
};

struct AnimController_AP : Panel_AP
{
    u8 pad08[0x278];
    AnimSeqVec_AP m_Sequences;  // +0x280
    u8 pad2a0[0x40];
    u16 m_ScriptSymPos;         // +0x2e0
    u16 m_ScriptSymSize;        // +0x2e2
    u16 pad2e4[2];
    u16 m_ScriptSymXPos;        // +0x2e8
    u16 m_ScriptSymYPos;        // +0x2ea
    u16 m_ScriptSymWide;        // +0x2ec
    u16 m_ScriptSymTall;        // +0x2ee
    u8 pad2f0[0x30];
    s32 m_nScreenWide;          // +0x320
    s32 m_nScreenTall;          // +0x324
};

static_assert(offsetof(AnimController_AP, m_Sequences) == 0x280, "Sequence vector");
static_assert(sizeof(AnimSequence_AP) == 0x28, "Sequence size");
struct ExprNode_AP
{
    ExprNode_AP* left;
    ExprNode_AP* right;
    s32 kind;
    s32 data;
};

static_assert(offsetof(AnimController_AP, m_nScreenWide) == 0x320, "Screen dimensions");
static_assert(sizeof(ExprNode_AP) == 24, "Term size");
struct ScriptSymbols_AP {};
struct Symbol_AP;
extern "C" Symbol_AP* ScriptSymbol_140480280(ScriptSymbols_AP* table, Symbol_AP* output, const char* name);
struct Symbol_AP
{
    u16 id;
    Symbol_AP() {}
    FORCEINLINE Symbol_AP& Find(ScriptSymbols_AP& symbols, const char* name) { return *ScriptSymbol_140480280(&symbols, this, name); }
};
struct ExprCalc_AP
{
    ExprNode_AP* m_pTree;         // +0x00
    char m_CurToken;              // +0x08
    u8 pad09[7];
    const char* m_pExpression;    // +0x10
    s32 m_CurPos;                 // +0x18
    char identifier[128];
    bool (*m_pVarFn)(const char*);               // +0xa0
    void (*m_pConvertFn)(const char*);           // +0xa8
};

extern "C"
{
    extern ISchemeMgr_AP* g_pSchemeMgr_14D40B3A8;
    extern ScriptSymbols_AP g_ScriptSyms_141F0A400;

    extern const char* __fastcall COM_Parse_140328120(const char* data, char* outToken, s32 maxLen);
    extern void __fastcall ParseAnimValue_1404850D0(AnimController_AP* self, AnimCmd_AP::Position* pos, float* outVal, const char* token, s32 screenDim);
    extern void __fastcall FreeExprTree_140471E20(ExprCalc_AP* self, ExprNode_AP*& pNode);
    extern bool __fastcall BuildExprTree_1404721B0(ExprCalc_AP* self, ExprNode_AP*& pNode);
    extern bool __fastcall EvalExprTree_140472330(ExprCalc_AP* self, ExprNode_AP*& pNode);
    extern void __fastcall RemoveSeq_140489EE0(AnimSeqVec_AP* vec, s32 idx);
    extern s32 __fastcall Q_stricmp_140466D30(const char* a, const char* b);
    extern s32 __cdecl sscanf_1401DBD60(const char* buf, const char* fmt, ...);
    extern void __fastcall SizedDelete_14117FCF0(void* p, size_t sz);
    extern bool __fastcall ExprVarFn_140471D40(const char*);
    extern void __fastcall ExprConvertFn_1401B3280(const char*);
}

static __forceinline u8 Lower_AP(u8 c)
{
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

static __forceinline const char* Q_stristr_AP(const char* text, const char* search)
{
    if (!text || !search)
        return nullptr;
    for (; *text; ++text)
    {
        if (Lower_AP((u8)*text) != Lower_AP((u8)*search))
            continue;
        const char* match = text + 1;
        const char* test = search + 1;
        while (*test)
        {
            if (!*match)
                return nullptr;
            const auto lhs = Lower_AP((u8)*match);
            const auto rhs = Lower_AP((u8)*test);
            if (lhs != rhs)
                break;
            ++match;
            ++test;
        }
        if (!*test)
            return text;
    }
    return nullptr;
}

template <class T>
static __forceinline s64 UtlMemCalcNewAlloc(s64 curAlloc, s64 newSize, s64 growSize)
{
    s64 nNewAlloc = UtlMemory_CalcNewAllocationCount(curAlloc, growSize, newSize, sizeof(T));
    if (nNewAlloc < newSize)
    {
        if (nNewAlloc == 0 && newSize < 0)
            return -1;
        while (nNewAlloc < newSize)
            nNewAlloc = (nNewAlloc + newSize) / 2;
    }
    return nNewAlloc;
}

template <class T>
static __forceinline void UtlVecGrow_AP(T*& mem, s64& allocCount, s64& growSize, s32& size, s32 num)
{
    assert(size >= 0 && size <= INT_MAX - num && allocCount >= size);
    s64 req = (s64)(size + num);
    assert(req <= allocCount || growSize >= 0);
    if (req - allocCount > 0 && growSize >= 0)
    {
        s64 newAlloc = UtlMemCalcNewAlloc<T>(allocCount, req, growSize);
        allocCount = newAlloc;
        if (mem)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            assert(g_pMemAlloc_14D40B538);
            mem = static_cast<T*>(g_pMemAlloc_14D40B538->ReallocImpl(mem, allocCount * sizeof(T)));
        }
        else
        {
            size_t bytes = newAlloc * sizeof(T);
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            assert(g_pMemAlloc_14D40B538);
            mem = static_cast<T*>(g_pMemAlloc_14D40B538->AllocImpl(bytes));
        }
    }
    assert(mem && allocCount >= req);
    size += num;
}

static __forceinline void EvalCondition_AP(ExprCalc_AP& expr, const char* token, char* scratch, bool& outRes)
{
    // Both callers require the two-character condition marker before evaluation.
    assert(strstr(token, "[$"));
    const char* pExpr = PointerOps::ThroughCarry(token);
    if (token[0] == '[')
    {
        size_t len = strlen(token);
        assert(len >= 2 && len < 512);
        strncpy(scratch, token + 1, len);
        if ((s64)len > 0)
            scratch[len - 1] = 0;
        if (scratch[len - 2] == ']')
            scratch[len - 2] = 0;
        pExpr = scratch;
    }
    expr.m_pExpression = pExpr;
    expr.m_pTree = nullptr;
    expr.m_pVarFn = ExprVarFn_140471D40;
    expr.m_pConvertFn = ExprConvertFn_1401B3280;
    expr.m_CurPos = 0;
    expr.m_CurToken = 0;
    if (*pExpr == ' ')
    {
        do {
            expr.m_CurPos++;
        } while (pExpr[expr.m_CurPos] == ' ');
    }
    expr.m_CurToken = pExpr[expr.m_CurPos++];

    if (BuildExprTree_1404721B0(&expr, expr.m_pTree))
        outRes = EvalExprTree_140472330(&expr, expr.m_pTree);
    if (expr.m_pTree)
    {
        FreeExprTree_140471E20(&expr, expr.m_pTree->left);
        FreeExprTree_140471E20(&expr, expr.m_pTree->right);
        SizedDelete_14117FCF0(expr.m_pTree, sizeof(ExprNode_AP));
    }
    expr.m_pTree = nullptr;
}

// The brace test folds ASCII case with a single unsigned range check.
static FORCEINLINE int CompareOpeningToken(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            x = (unsigned)(x - 'A') <= 25 ? x + 32 : x;
            y = (unsigned)(y - 'A') <= 25 ? y + 32 : y;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            x = (unsigned)(x - 'A') <= 25 ? x + 32 : x;
            y = (unsigned)(y - 'A') <= 25 ? y + 32 : y;
            if (x != y) return x - y;
        }
    }
}

// @decomp va=0x1404853b0 symbol=AnimController_ParseScriptFile_1404853B0 linkage=internal status=cleaned name=vgui::AnimationController::ParseScriptFile subsys=vgui_and_input
static DECOMP_NOINLINE bool AnimController_ParseScriptFile_1404853B0(AnimController_AP* self, const char* pData, s32 length)
{
    ISchemeMgr_AP* mgr = g_pSchemeMgr_14D40B3A8;
    IScheme_AP* pScheme = mgr->vtbl->GetIScheme(mgr, self->vtbl->GetScheme(self));
    s32 screenWide = self->m_nScreenWide;
    s32 screenTall = self->m_nScreenTall;
    // Check cursors returned by the token reader against the bytes actually read.
    struct ScriptContext
    {
        ExprCalc_AP e;
        // The bounds are initialized and checked only in builds with assertions.
        const char* script;
        s32 length;
        ScriptContext(const char* source, s32 bytes)
        {
            e.m_pTree = nullptr;
#ifndef NDEBUG
            script = source;
            length = bytes;
            assert(script && length >= 0 && script[length] == 0);
#endif
        }

#ifndef NDEBUG
        bool Contains(const char* p) const
        {
            return !p || (p >= script && p <= script + length);
        }
#endif

        FORCEINLINE const char* Checked(const char* p) const
        {
            assert(Contains(p));
            return p;
        }
        FORCEINLINE ~ScriptContext()
        {
            if (e.m_pTree)
            {
                FreeExprTree_140471E20(&e, e.m_pTree->left);
                FreeExprTree_140471E20(&e, e.m_pTree->right);
                SizedDelete_14117FCF0(e.m_pTree, sizeof(ExprNode_AP));
            }
        }
    } context(pData, length);
    ExprCalc_AP& expr = context.e;

    char token[512];
    char scratch[512];
    char subToken[32];

    const char* p = context.Checked(COM_Parse_140328120(pData, token, sizeof(token)));
    while (token[0])
    {
        AnimSeqVec_AP* pSeqs = &self->m_Sequences;
        bool keepSequence = true;
        if (V_stricmp_Unrolled(token, "event") != 0)
        {
            return false;
        }

        p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
        if (strlen(token) < 1)
        {
            return false;
        }

        u16 seqSym = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
        s32 seqIdx = pSeqs->m_Size;
        UtlVecGrow_AP(pSeqs->m_pMemory, pSeqs->m_nAllocationCount, pSeqs->m_nGrowSize, pSeqs->m_Size, 1);
        AnimSequence_AP* seq = new (&pSeqs->m_pMemory[seqIdx]) AnimSequence_AP;
        seq->cmdList.m_pMemory = nullptr;
        seq->cmdList.m_nAllocationCount = 0;
        seq->cmdList.m_nGrowSize = 0;
        seq->cmdList.m_Size = 0;
        seq = &pSeqs->m_pMemory[seqIdx];
        seq->name = seqSym;
        seq->duration = 0.0f;

        p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
        if (Q_stristr_AP(token, "[$"))
        {
            EvalCondition_AP(expr, token, scratch, keepSequence);
            p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
        }

        if (CompareOpeningToken(token, "{") != 0)
        {
            return false;
        }

        while (token[0])
        {
            p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
            if (token[0] == '}')
                break;

            AnimCmdVec_AP* cv = &seq->cmdList;
            s32 cmdIdx = cv->m_Size;
            UtlVecGrow_AP(cv->m_pMemory, cv->m_nAllocationCount, cv->m_nGrowSize, cv->m_Size, 1);
            AnimCmd_AP* cmd = cv->m_pMemory + cmdIdx;
            new (cmd) AnimCmd_AP;
            memset(cmd, 0, sizeof(*cmd));

            if (V_stricmp_Unrolled(token, "animate") == 0)
            {
                cmd->cmdType = 0;
                auto* anim = &cmd->position;

                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                anim->target = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                anim->var = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));

                if (anim->var == self->m_ScriptSymPos)
                {
                    ParseAnimValue_1404850D0(self, anim, &anim->start.a, token, screenWide);
                    const char* sp = COM_Parse_140328120(token, subToken, 32);
                    COM_Parse_140328120(sp, subToken, 32);
                    ParseAnimValue_1404850D0(self, anim, &anim->start.b, subToken, screenTall);
                }
                else if (anim->var == self->m_ScriptSymXPos)
                {
                    ParseAnimValue_1404850D0(self, anim, &anim->start.a, token, screenWide);
                }
                else if (anim->var == self->m_ScriptSymYPos)
                {
                    ParseAnimValue_1404850D0(self, anim, &anim->start.a, token, screenTall);
                }
                else
                {
                    if (!sscanf_1401DBD60(token, "%f %f %f %f", &anim->start.a, &anim->start.b, &anim->start.c, &anim->start.d))
                    {
                        ISchemeVtbl_AP::Color_AP defCol = { 0, 0, 0, 0 };
                        ISchemeVtbl_AP::Color_AP col;
                        pScheme->vtbl->GetColor(pScheme, &col, token, defCol);
                        if (memcmp(&col, &defCol, sizeof(col)) == 0)
                        {
                            ISchemeVtbl_AP::Color_AP defCol2 = { 255, 0, 255, 255 };
                            ISchemeVtbl_AP::Color_AP tmp;
                            col = *pScheme->vtbl->GetColor(pScheme, &tmp, token, defCol2);
                        }
                        anim->start.a = (float)col.r;
                        anim->start.b = (float)col.g;
                        anim->start.c = (float)col.b;
                        anim->start.d = (float)col.a;
                    }
                }

                if (anim->var == self->m_ScriptSymSize)
                {
                    if (self->vtbl->IsProportional(self))
                    {
                        {
                            auto* scale = g_pSchemeMgr_14D40B3A8;
                            anim->start.a = (float)scale->vtbl->GetProportionalScaledValueEx(scale, self->vtbl->GetScheme(self), (int)anim->start.a);
                        }
                        {
                            auto* scale = g_pSchemeMgr_14D40B3A8;
                            anim->start.b = (float)scale->vtbl->GetProportionalScaledValueEx(scale, self->vtbl->GetScheme(self), (int)anim->start.b);
                        }
                    }
                }
                else if (anim->var == self->m_ScriptSymWide || anim->var == self->m_ScriptSymTall)
                {
                    if (self->vtbl->IsProportional(self))
                    {
                        {
                            auto* scale = g_pSchemeMgr_14D40B3A8;
                            anim->start.a = (float)scale->vtbl->GetProportionalScaledValueEx(scale, self->vtbl->GetScheme(self), (int)anim->start.a);
                        }
                    }
                }

                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                if (V_stricmp_Unrolled(token, "Accel") == 0)
                {
                    anim->interpolator = 1;
                }
                else if (V_stricmp_Unrolled(token, "Deaccel") == 0)
                {
                    anim->interpolator = 2;
                }
                else if (V_stricmp_Unrolled(token, "Spline") == 0)
                {
                    anim->interpolator = 5;
                }
                else if (V_stricmp_Unrolled(token, "Pulse") == 0)
                {
                    anim->interpolator = 3;
                    p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                    anim->interpParam = (float)atof(token);
                }
                else if (V_stricmp_Unrolled(token, "Flicker") == 0)
                {
                    anim->interpolator = 4;
                    p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                    anim->interpParam = (float)atof(token);
                }
                else if (Q_stricmp_140466D30(token, "Bounce") == 0)
                {
                    anim->interpolator = 6;
                }
                else
                {
                    anim->interpolator = 0;
                }

                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                anim->startTime = (float)atof(token);
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                anim->duration = (float)atof(token);

                float endTime = anim->startTime + anim->duration;
                AnimSequence_AP* sDur = seq;
                if (endTime > sDur->duration)
                    sDur->duration = endTime;
            }
            else if (V_stricmp_Unrolled(token, "runevent") == 0)
            {
                cmd->cmdType = 1;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.target = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.start.b = (float)atof(token);
            }
            else if (V_stricmp_Unrolled(token, "stopevent") == 0)
            {
                cmd->cmdType = 2;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.target = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.start.b = (float)atof(token);
            }
            else if (V_stricmp_Unrolled(token, "StopPanelAnimations") == 0)
            {
                cmd->cmdType = 4;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.target = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.start.b = (float)atof(token);
            }
            else if (V_stricmp_Unrolled(token, "stopanimation") == 0)
            {
                cmd->cmdType = 3;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.target = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.var = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.start.b = (float)atof(token);
            }
            else if (V_stricmp_Unrolled(token, "SetFont") == 0)
            {
                cmd->cmdType = 5;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.target = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.var = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                const u16 value = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                memcpy(&cmd->position.start.a, &value, sizeof(value));
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.start.b = (float)atof(token);
            }
            else if (Q_stricmp_140466D30(token, "SetTexture") == 0)
            {
                cmd->cmdType = 6;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.target = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.var = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                const u16 value = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                memcpy(&cmd->position.start.a, &value, sizeof(value));
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.start.b = (float)atof(token);
            }
            else if (Q_stricmp_140466D30(token, "SetString") == 0)
            {
                cmd->cmdType = 7;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.target = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.var = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                const u16 value = Symbol_AP().Find(g_ScriptSyms_141F0A400, token).id;
                memcpy(&cmd->position.start.a, &value, sizeof(value));
                p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
                cmd->position.start.b = (float)atof(token);
            }
            else
            {
                return false;
            }

            // Peek ahead. A token without a condition belongs to the next command.
            const char* afterCondition = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
            if (Q_stristr_AP(token, "[$"))
            {
                bool bKeep = false;
                EvalCondition_AP(expr, token, scratch, bKeep);
                if (!bKeep)
                {
                    s64 nShift = cv->m_Size - cmdIdx - 1;
                    if (nShift > 0)
                        memmove(&cv->m_pMemory[cmdIdx], &cv->m_pMemory[cmdIdx + 1], nShift * sizeof(AnimCmd_AP));
                    cv->m_Size--;
                }
                p = afterCondition;
            }
        }

        if (keepSequence)
        {
            s32 count = self->m_Sequences.m_Size - 1;
            for (s32 i = 0; i < count; ++i)
            {
                if (pSeqs->m_pMemory[i].name == seqSym)
                {
                    RemoveSeq_140489EE0(pSeqs, seqIdx);
                    break;
                }
            }
        }
        else
        {
            RemoveSeq_140489EE0(pSeqs, seqIdx);
        }

        p = context.Checked(COM_Parse_140328120(p, token, sizeof(token)));
    }

    return true;
}

struct AnimFiles {
    struct Base {
        struct Methods {
            void* reserved[2];
            void* (*Open)(Base*, const char*, const char*, const char*, int);
            void (*Close)(Base*, void*);
            void* p20[3];
            size_t (*Size)(Base*, void*);
        }* methods;
    };
    struct Methods {
        void* reserved[60];
        size_t (*ReadEx)(AnimFiles*, char*, size_t, size_t, void*);
    }* methods;
    Base base;
};
extern "C" AnimFiles* g_Files_14D40B390;

static FORCEINLINE AnimFiles::Base* FileBase(AnimFiles* const& files)
{
    return &files->base;
}

// @decomp va=0x140484fb0 symbol=Viewport_Load_140484FB0 status=cleaned name=vgui::AnimationController::LoadScriptFile subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Viewport_Load_140484FB0(AnimController_AP* self, const char* path)
{
    auto* fs = &g_Files_14D40B390->base;
    void* file = fs->methods->Open(fs, path, "rt", nullptr, 0);
    if (!file) return false;
    fs = &g_Files_14D40B390->base;
    size_t size = fs->methods->Size(fs, file);
    assert(size <= INT_MAX);
    size_t capacity = size + 1;
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    assert(g_pMemAlloc_14D40B538);
    char* text = static_cast<char*>(g_pMemAlloc_14D40B538->AllocImpl(capacity));
    assert(text);
    auto* reader = g_Files_14D40B390;
    size_t used = reader->methods->ReadEx(reader, text, capacity, size, file);
    assert(used <= size);
    text[used] = 0;
    fs = FileBase(g_Files_14D40B390);
    fs->methods->Close(fs, file);
    bool success = AnimController_ParseScriptFile_1404853B0(self, text, static_cast<int>(used));
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    assert(g_pMemAlloc_14D40B538);
    g_pMemAlloc_14D40B538->FreeImpl(text);
    return success;
}
