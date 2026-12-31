#include "tier0/pointer_bits.h"
#include <intrin.h>
// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /GA /fp:precise
// AI schedule script parser.
#include "tier0/platform.h"
#include <string.h>

namespace AIScheduleParser
{
struct IParserVtbl
{
    u8 pad00[0x248];
    const char* (*NextToken)(void*, const char* text, char* outBuf, s32 bufSize);
};
struct IParser { IParserVtbl* vtbl; };

struct TaskEntry
{
    s32 iTask;     // +0x00
    float flData;  // +0x04
};

struct ScheduleDef
{
    s32 iSchedule;       // +0x00
    u32 bits[3];         // +0x04 .. +0x0f (12 bytes)
    u8 bDefined;         // +0x10
    u8 pad11[0x03];
    s32 nTasks;          // +0x14
    TaskEntry tasks[20]; // +0x18 .. +0xb7
};
static_assert(sizeof(ScheduleDef) == 0xb8, "ScheduleDef size");

struct ScheduleLoader
{
    void* pSchedules;     // +0x000
    u8 pad008[0x640];
    void* pTasks;         // +0x648
    u8 pad650[0x640];
    void* pInterrupts;    // +0xc90
};

struct RBNodeLinks
{
    u16 left;   // +0x00
    u16 right;  // +0x02
};

struct RBNode
{
    u16 left;      // +0x00
    u16 right;     // +0x02
    u16 parent;    // +0x04
    u16 tag;       // +0x06
    const char* key; // +0x08
    s32 value;     // +0x10
    s32 pad14;     // +0x14
};
static_assert(sizeof(RBNode) == 0x18, "RBNode size");

struct ActivityDict
{
    bool (*lessFn)(const char* const*, const char* const*); // +0x00
    RBNode* nodes;    // +0x08
    u16 numAlloc;     // +0x10
    u8 pad12[0x0e];
    u16 root;         // +0x20
    u8 pad22[0x04];
    u16 maxElems;     // +0x26
};

extern "C" IParser* g_pParser_14D4EC388;
extern "C" ScheduleDef g_Schedules_165C4EF30[];
extern "C" ActivityDict* g_pActDict_1657895E0;
struct ActSlot { s32 id; s32 pad; };
extern "C" ActSlot* g_pActTable_1657892E8;

extern "C" s32 FindSymbol_140C95E10(void*, const char*);
extern "C" RBNodeLinks* GetNode_1401B5460(ActivityDict*, u16);
namespace ServerEntityNames
{
static FORCEINLINE int Compare(const char* left, const char* right)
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
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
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
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}

extern "C" const char* g_names_14150BD60[30];


extern "C" s32 ParseHintFlags_140EFC1C0(const char*, s64);
extern "C" double V_atof_1411B2F0C(const char*);
extern "C" s32 Q_stricmp_140466D30(const char*, const char*);

static FORCEINLINE u32 ToLower(u32 c)
{
    return (c - 'A' <= 25u) ? (c + 32u) : c;
}

static inline int Stricmp2(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const unsigned char*>(left);
    auto* b = reinterpret_cast<const unsigned char*>(right);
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
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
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
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

static FORCEINLINE s32 StrnicmpTask(const char* a, const char* b, size_t n)
{
    while (n > 0)
    {
        n--;
        s32 c1 = (s8)*a++;
        s32 c2 = (s8)*b++;
        if (c1 != c2)
        {
            s32 u1 = (c1 - 'a' <= 25u) ? (c1 - 32) : c1;
            s32 u2 = (c2 - 'a' <= 25u) ? (c2 - 32) : c2;
            if (u1 != u2)
                return 1;
            c1 = u1;
        }
        if (c1 == 0)
            return 0;
    }
    return 0;
}

static FORCEINLINE u16 FindActivityNode(ActivityDict* dict, const char* name)
{
    u16 cur = dict->root;
    while (cur != 0xffff)
    {
        if (dict->lessFn(&name, &dict->nodes[cur].key))
            cur = GetNode_1401B5460(dict, cur)->left;
        else if (dict->lessFn(&dict->nodes[cur].key, &name))
            cur = GetNode_1401B5460(dict, cur)->right;
        else
            break;
    }
    return cur;
}

} // namespace AIScheduleParser
using namespace AIScheduleParser;
namespace {
static DECOMP_NOINLINE int GetBitByName_140C9DC50(void*, const char* name)
{
    for (int i = 0; i < 30; ++i)
        if (!ServerEntityNames::Compare(name, g_names_14150BD60[i]))
            return 1 << i;
    return -1;
}
}

// @decomp va=0x140c9dd50 symbol=ParseSchedule_140C9DD50 status=cleaned name=ParseSchedule subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ParseSchedule_140C9DD50(void* self, void* unused, const char* text, ScheduleLoader* loader, const char** outEnd)
{
    char token[0x400];
    char lastTask[0x400];
    text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);

    while (Stricmp2("Schedule", token) == 0)
    {
        text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
        if (outEnd)
            *outEnd = text;

        s32 schedId = FindSymbol_140C95E10(loader->pSchedules, token);
        if (schedId == -1)
            return false;

        ScheduleDef* schedInput = &g_Schedules_165C4EF30[schedId];
        unsigned __int64 schedBits;
        _addcarry_u64(0, reinterpret_cast<unsigned __int64>(schedInput), 0, &schedBits);
        ScheduleDef* sched = reinterpret_cast<ScheduleDef*>(schedBits);
        if (sched->bDefined)
            return false;

        sched->iSchedule = schedId;
        sched->bDefined = 1;
        sched->nTasks = 0;
        if (sched->bits)
            memset(sched->bits, 0, sizeof(sched->bits));

        text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
        if (Stricmp2(token, "Tasks") != 0)
            return false;

        text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
        if (outEnd)
            *outEnd = text;

        while (token[0] != 0)
        {
            const char* tp = "TASK_";
            if (Stricmp2("Interrupts", token) == 0)
                break;

            s32 taskId = FindSymbol_140C95E10(loader->pTasks, token);
            if (taskId == -1)
                return false;
            if (sched->nTasks >= 20)
                return false;

            sched->tasks[sched->nTasks].iTask = taskId;
            text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);

            s32 val_i;
            if (Stricmp2("Activity", token) == 0)
            {
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                if (Stricmp2(token, ":") != 0)
                    return false;
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);

                u16 node = FindActivityNode(g_pActDict_1657895E0, token);
                s32 actId;
                if (node < g_pActDict_1657895E0->numAlloc && node <= g_pActDict_1657895E0->maxElems && GetNode_1401B5460(g_pActDict_1657895E0, node)->left != node)
                {
                    s32 idx = g_pActDict_1657895E0->nodes[node].value;
                    if (idx >= 0)
                    {
                        ActSlot* slot = &g_pActTable_1657892E8[idx];
                        if (slot)
                            actId = slot->id;
                        else
                            actId = -1;
                    }
                    else
                        actId = -1;
                }
                else
                    actId = -1;
                sched->tasks[sched->nTasks].flData = (float)actId;
                if (sched->tasks[sched->nTasks].flData == -1.0f)
                    return false;
            }
            else if (Stricmp2("Task", token) == 0)
            {
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                if (Stricmp2(token, ":") != 0)
                    return false;
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                val_i = FindSymbol_140C95E10(loader->pTasks, token);
                goto set_val;
            }
            else if (Stricmp2("Schedule", token) == 0)
            {
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                if (Stricmp2(token, ":") != 0)
                    return false;
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                val_i = FindSymbol_140C95E10(loader->pSchedules, token);
                goto set_val;
            }
            else if (Stricmp2("State", token) == 0)
            {
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                if (Stricmp2(token, ":") != 0)
                    return false;
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                if (Stricmp2(token, "NONE") == 0) val_i = 0;
                else if (Stricmp2(token, "IDLE") == 0) val_i = 1;
                else if (Stricmp2(token, "COMBAT") == 0) val_i = 3;
                else if (Stricmp2(token, "ALERT") == 0) val_i = 2;
                else if (Stricmp2(token, "SCRIPT") == 0) val_i = 6;
                else if (Stricmp2(token, "DEAD") == 0) val_i = 7;
                else val_i = -1;
                goto set_val;
            }
            else if (Stricmp2("Memory", token) == 0)
            {
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                if (Stricmp2(token, ":") != 0)
                    return false;
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                s32 mem = -1;
                if (Stricmp2(token, "PROVOKED") == 0) mem = 1;
                else if (Stricmp2(token, "INCOVER") == 0) mem = 2;
                else if (Stricmp2(token, "SUSPICIOUS") == 0) mem = 4;
                else if (Stricmp2(token, "PATH_FAILED") == 0) mem = 0x20;
                else if (Q_stricmp_140466D30(token, "PATH_INTERRUPTED") == 0) mem = 0x40;
                else if (Q_stricmp_140466D30(token, "LOCKED_HINT") == 0) mem = 0x400;
                else if (Q_stricmp_140466D30(token, "TURNING") == 0) mem = 0x2000;
                else if (Q_stricmp_140466D30(token, "CUSTOM4") == 0) mem = 0x10000000;
                else if (Q_stricmp_140466D30(token, "CUSTOM3") == 0) mem = 0x20000000;
                else if (Q_stricmp_140466D30(token, "CUSTOM2") == 0) mem = 0x40000000;
                else if (Q_stricmp_140466D30(token, "CUSTOM1") == 0) mem = (s32)0x80000000u;
                sched->tasks[sched->nTasks].flData = (float)mem;
                if (sched->tasks[sched->nTasks].flData == -1.0f)
                    return false;
                goto next_task;
            }
            else if (Stricmp2("HintFlags", token) == 0)
            {
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                if (Stricmp2(token, ":") != 0)
                    return false;
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                s64 len = (s64)strlen(token);
                if (len <= 0)
                    val_i = 0;
                else
                    val_i = ParseHintFlags_140EFC1C0(token, len);
                goto set_val;
            }
            else if (Stricmp2("Interrupts", token) == 0 || StrnicmpTask(tp, token, 5) == 0)
            {
                return false;
            }
            else if (Stricmp2("Flag", token) == 0)
            {
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                if (Stricmp2(token, ":") != 0)
                    return false;
                text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
                val_i = GetBitByName_140C9DC50(nullptr, token);
                goto set_val;
            }
            else
            {
                sched->tasks[sched->nTasks].flData = (float)V_atof_1411B2F0C(token);
            }
            goto next_task;

        set_val:
            sched->tasks[sched->nTasks].flData = (float)val_i;
            if (sched->tasks[sched->nTasks].flData == -1.0f)
                return false;

        next_task:
            sched->nTasks++;
            strncpy(lastTask, token, 0x400);
            lastTask[0x3ff] = 0;
            text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
            if (Stricmp2(token, ":") == 0)
                return false;
        }

        text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
        while (token[0] != 0)
        {
            const char* tp = "TASK_";
            if (Stricmp2("Schedule", token) == 0)
                break;
            if (Stricmp2("End_Schedule", token) == 0)
                break;

            s32 intrId = FindSymbol_140C95E10(loader->pInterrupts, token);
            if (intrId == -1)
                return false;
            s32 bidx = intrId >> 5;
            s32 bbit = 1 << (intrId & 0x1f);
            sched->bits[bidx] |= bbit;
            text = g_pParser_14D4EC388->vtbl->NextToken(g_pParser_14D4EC388, text, token, 0x400);
        }
    }

    if (outEnd)
        *outEnd = text;
    return true;
}
