#include <new>
// @decomp-ltcg
#include <intrin.h>
#include <string.h>
namespace ClientSettings
{
struct Player;
struct Edicts
{
    char pad[0x40];
    short flags[16384];
    char pad1[0x3c040 - 0x8040];
    void* entities[16384];
};
struct Globals { char pad[0x3c]; int mode; char gap[0x38]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Engine
{
    struct Methods
    {
        void* pad[15];
        bool (*Connected)(Engine*, int);
        void* gap[32];
        const char* (*Value)(Engine*, int, const char*);
        const char* (*Name)(Engine*, int);
        void* gap2[9];
        bool (*Dedicated)(Engine*);
    };
    Methods* methods;
};
extern Engine* g_Engine_14D4EC388;
extern int Parse_14047C560(const char*);
extern int ToInt_1411ADD80(const char*);
extern void Copy_1405A0620(char*, const char*, size_t);
struct Player
{
    char pad[0x58];
    short index;
    char pad1[0x5960 - 0x5a];
    char name[256];
    char pad2[0x5e74 - 0x5a60];
    bool connected;
    char pad3[0x6104 - 0x5e75];
    bool lagCompensation, predictWeapons, predict;
    char pad4[5];
    bool searching;
    char pad5[0x612c - 0x610d];
    bool hasMic, party, partialInstall, discardedData;
    char pad6[0x6c20 - 0x6130];
    __int64 state;
    bool pending;

    int Id() const { return index != -1 ? index : 0; }
    const char* Value(const char* key) const
    {
        return g_Engine_14D4EC388->methods->Value(g_Engine_14D4EC388, Id(), key);
    }
    template<class T> void Set(T& field, T value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            field = value;
        }
    }
};
static __declspec(noinline) void UpdateClient_140BB47A0(void*, Player* p)
{
    const char* name = g_Engine_14D4EC388->methods->Name(g_Engine_14D4EC388, p->Id());
    if (strcmp(p->name, name) && name)
        Copy_1405A0620(p->name, name, sizeof(p->name));
    p->Set(p->hasMic, ToInt_1411ADD80(p->Value("hasMic")) != 0);
    p->Set(p->party, ToInt_1411ADD80(p->Value("inPartyChat")) != 0);
    p->partialInstall = ToInt_1411ADD80(p->Value("hasPartialInstall")) != 0;
    p->discardedData = ToInt_1411ADD80(p->Value("hasAnyAssetsWithDiscardedStreamableData")) != 0;
    p->Set(p->connected, g_Engine_14D4EC388->methods->Connected(g_Engine_14D4EC388, p->Id()));
}
struct Argument { void* instance; int pad, type; };
extern char g_PlayerType_142899260, g_EntityType_142895798;
extern Player* Cast_14119FA5C(void*, int, void*, void*, int);
extern void* g_Callback_141729568;
extern void* g_VM_14D4EA680;
extern void* Instance_140B5EB70(Player*);
extern void Call_141055BF0(void*, void*, Argument*, int, void*, void*);
}
using namespace ClientSettings;

// @decomp va=0x140d5f390 symbol=ClientSettingsChanged status=cleaned name=CServerGameClients::vfunc_7 subsys=server_and_world
extern "C" void ClientSettingsChanged(void* self, short index)
{
    void* entity = index == -1 ? nullptr : gpGlobals_14D4EC368->edicts->entities[index];
    Player* p = Cast_14119FA5C(entity, 0, &g_EntityType_142895798, &g_PlayerType_142899260, 0);
    if (!p)
        return;
    bool predict = Parse_14047C560(p->Value("cl_predict")) != 0;
    if (predict)
        p->lagCompensation = Parse_14047C560(p->Value("cl_lagcompensation")) != 0;
    else
        p->lagCompensation = false;
    if (g_Engine_14D4EC388->methods->Dedicated(g_Engine_14D4EC388) && gpGlobals_14D4EC368->mode == 3)
        predict = false;
    if (predict)
    {
        Engine* engine = g_Engine_14D4EC388;
        new (&p->predict) bool(predict);
        p->predictWeapons = Parse_14047C560(engine->methods->Value(engine, p->Id(), "cl_predictweapons")) != 0;
    }
    else
    {
        p->predict = false;
        p->predictWeapons = false;
    }
    bool old = p->searching;
    bool searching = Parse_14047C560(p->Value("match_searching")) != 0;
    if (old != searching)
    {
        if (g_Callback_141729568)
        {
            Argument arg;
            void* instance = Instance_140B5EB70(p);
            arg.type = 0x230000;
            arg.instance = instance;
            Call_141055BF0(g_VM_14D4EA680, g_Callback_141729568, &arg, 1, nullptr, nullptr);
        }
        p->searching = searching;
    }
    p->Set(p->state, 0LL);
    p->pending = false;
    UpdateClient_140BB47A0(self, p);
}
