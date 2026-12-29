// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ConVar { byte pad[0x6c]; int value; };
struct State
{
    byte reserved[0x58];
    char chat[256];
    int id;
    byte unused[0x18];
    unsigned duration;
    bool ready;
    byte tail[7];
};
struct Entry { int id; byte pad[0x574]; };
struct Response { byte pad[8]; int status; byte rest[20]; byte* data; };
struct Request { void* reserved; Response* response; };
struct Engine
{
    struct Table
    {
        byte pad[0xa18];
        void (*Label)(Engine*, const char*, int, int, char*, int, void*);
    }* table;
};
struct Field
{
    const char* name;
    int type;
    unsigned count;
    union { Field** list; const char* text; };
    Field* next;
};
struct Root { int type; unsigned count; Field* first; };
struct Pool
{
    void* allocate;
    void (*release)(Pool*, Root*);
};
extern "C" {
extern Pool g_Pool_14171C180;
extern State g_States_141873228[];
extern Entry g_Entries_14C064494[];
extern Request g_Requests_14C113490[];
extern ConVar* g_Limit_141873878;
extern ConVar* g_Report_1418739B8;
extern ConVar* g_Record_141873A58;
extern Engine* g_Engine_14D415040;
extern void* g_Lock_141873828;
extern bool g_Pending_14187321B;
extern unsigned g_AudioMS_141873210;
extern byte g_Active_14187321A;
extern const char* g_Platform_141302DD0;
__declspec(dllimport) void AcquireSRWLockExclusive(void*);
__declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void SendStat_140234980(const char*, ...);
void Finish_14033BE40(State*);
void FreeValue_140444890(Root*, Pool*);
int Compare_1411BE9F4(const char*, const char*);
void Append_14034F5B0(char*, size_t, const char*, ...);
Root* ParseDocument(const char*, byte*, int, unsigned**);
}

static DECOMP_NOINLINE Root* ReadManifest_140446F20(const char* name, byte* data, int type, void*, unsigned** indices)
{
    return ParseDocument(name, data, type, indices);
}

static FORCEINLINE Field* Find(Field* f, const char* name)
{
    for (; f; f = f->next)
        if (!Compare_1411BE9F4(f->name, name))
            break;
    return f;
}
}

extern "C" __declspec(dllexport) Root* ParseSpeechDocument(const char* name, byte* data, int type, unsigned** indices)
{
    return ReadManifest_140446F20(name, data, type, nullptr, indices);
}

// @decomp va=0x14033bfb0 symbol=SpeechToText_ResponseParser_14033BFB0 status=cleaned name=SpeechToText_ResponseParser subsys=network
extern "C" DECOMP_NOINLINE bool SpeechToText_ResponseParser_14033BFB0(Request* request, unsigned slot)
{
    AcquireSRWLockExclusive(&g_Lock_141873828);
    State& state = g_States_141873228[slot];
    int id = state.id;
    unsigned index = _mm_cvtsi128_si32(_mm_cvtsi32_si128((u16)id));
    Request* expected;
    if (index > 512)
        expected = nullptr;
    else if (g_Entries_14C064494[index].id != id)
        expected = nullptr;
    else
        expected = &g_Requests_14C113490[index];
    if (expected != request)
        return true;

    bool success = false, spoken = false;
    if (request->response->status != 200)
    {
        if (g_Active_14187321A < g_Limit_141873878->value && g_Report_1418739B8->value)
        {
            SendStat_140234980("speechtotext.stats_highres.%s.errors.%i:1|c\n", g_Platform_141302DD0, request->response->status);
            ++g_Active_14187321A;
            g_Pending_14187321B = true;
        }
    }
    else
    {
        Root* root = ReadManifest_140446F20("speechToTextParser", request->response->data, 4, nullptr, nullptr);
        if (root)
        {
            success = true;
            Field* results = root->type == 8 ? Find(root->first, "results") : nullptr;
            if (results && results->type == 0x1008 && results->count > 0)
            {
                for (size_t i = 0; i < results->count; ++i)
                {
                    Field* alternatives = Find(results->list[i], "alternatives");
                    if (!alternatives || alternatives->type != 0x1008 || alternatives->count <= 0)
                        continue;
                    Field* text = Find(alternatives->list[0], "transcript");
                    if (!text || text->type != 2)
                        continue;
                    if (!spoken)
                    {
                        char label[32];
                        g_Engine_14D415040->table->Label(g_Engine_14D415040, "#HUD_CHAT_VOIP", 0, 0, label, sizeof(label), nullptr);
                        Append_14034F5B0(state.chat, sizeof(state.chat), "%s ", label);
                        spoken = true;
                    }
                    Append_14034F5B0(state.chat, sizeof(state.chat), "%s", text->text);
                }
            }
            FreeValue_140444890(root, &g_Pool_14171C180);
            g_Pool_14171C180.release(&g_Pool_14171C180, root);
            if (g_Record_141873A58->value)
            {
                g_AudioMS_141873210 += state.duration;
                g_Pending_14187321B = true;
            }
        }
        else if (g_Active_14187321A < g_Limit_141873878->value && g_Report_1418739B8->value)
        {
            SendStat_140234980("speechtotext.stats_highres.%s.errors.parse:1|c\n", g_Platform_141302DD0);
            ++g_Active_14187321A;
            g_Pending_14187321B = true;
        }
    }
    if (spoken)
        state.ready = true;
    else
        Finish_14033BE40(&state);
    ReleaseSRWLockExclusive(&g_Lock_141873828);
    return success;
}
