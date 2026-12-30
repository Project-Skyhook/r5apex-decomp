// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <stdlib.h>

// --- Merged from zqec_create8.cpp ---
namespace src_m0 {
// Engine core: creates and connects core application systems during startup.

namespace
{
struct System
{
    struct Methods
    {
        void* reserved0;
        bool (*Connect)(System*, void*);
        void* reserved2[2];
        int (*Init)(System*);
        void* reserved5[6];
        int (*FindParm)(System*, const char*);
        void* reserved12;
        void (*SetShaderAPI)(System*, int);
    }* methods;

    FORCEINLINE bool Connect(void* factory) { return methods->Connect(this, factory); }
    FORCEINLINE int Init() { return methods->Init(this); }
    FORCEINLINE int FindParm(const char* name) { return methods->FindParm(this, name); }
    FORCEINLINE void SetShaderAPI(int api) { methods->SetShaderAPI(this, api); }
};
struct Group
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void RegisterSystems() = 0;
};
extern "C"
{
    __declspec(dllimport) long CoInitialize(void*);
    void PrepareSystems_140466C00();
    void InitServices_140D38D20();
    void RegisterServices_140D396D0();
    void FinishSystems_1402BAC80();
    void Error_140464C60(const char*, ...);
    extern bool g_ServicesInitialized_16981D18C;
    extern bool g_CommandLineReady_167208B0D;
    extern System g_CommandLine_141F07600;
    extern System* g_pFileSystem_14171A598;
    extern System g_Cvar_141F0EC60;
    extern System g_MaterialAPI_1635A6540;
    extern System g_System2F8_1417320B8;
    extern System g_StudioRender_141F073D0;
    extern System g_System310_14187A8A0;
    extern System g_DataCache_14172FDA0;
    extern System g_ModelCache_14172E090;
    extern System g_System338_141738C08;
    extern System g_System318_141F10730;
    extern System g_System340_141F03730;
    extern System g_VGui_1641E5740;
    extern System g_System3B8_1641E58D0;
    extern System g_System358_141738AF8;
    extern System g_System3A8_141F0ACB0;
    extern System g_System370_141F0AD10;
    extern System g_InputSystem_141878F00;
    extern System g_System350_141878DC0;
    extern System g_System2E8_141733908;
    extern System g_System3A0_14187AA40;
    extern System g_EngineAPI_141874C40;
    extern System g_Avi_141746EE0;
    extern System g_System2F0_160735450;
    extern System g_Surface_1641EE770;
    extern System* g_pCvar_14D40B300;
    extern System* g_pCvarAlias_14D40B348;
    extern System* g_pMaterialAPI_14D40B320;
    extern System* g_pSystem2F8_14D40B2F8;
    extern System* g_pStudioRender_14D40B330;
    extern System* g_pStudioAlias_14D40B2E0;
    extern System* g_pSystem310_14D40B310;
    extern System* g_pSystem388_14D40B388;
    extern System* g_pDataCache_14D40B368;
    extern System* g_pModelCache_14D40B328;
    extern System* g_pSystem338_14D40B338;
    extern System* g_pSystem318_14D40B318;
    extern System* g_pSystem340_14D40B340;
    extern System* g_pVGui_14D40B3C0;
    extern System* g_pSystem3B8_14D40B3B8;
    extern System* g_pSystem358_14D40B358;
    extern System* g_pSystem3A8_14D40B3A8;
    extern System* g_pSystem370_14D40B370;
    extern System* g_pInputSystem_14D40B380;
    extern System* g_pSystem350_14D40B350;
    extern System* g_pSystem2E8_14D40B2E8;
    extern System* g_pSystem3A0_14D40B3A0;
    extern System* g_pEngineAPI_14D40B2D8;
    extern System* g_pAvi_14D40B308;
    extern System* g_pSystem2F0_14D40B2F0;
    extern System* g_pMaterials_14D40B378;
    extern System* g_pSurface_14D40B3B0;
    extern System* g_pMatSystemSurface_14D40B360;
    extern System* g_pOptional_14D40B398;
}
}

// @decomp va=0x14044afa0 symbol=CreateAppSystems_14044AFA0 status=cleaned name=CSourceAppSystemGroup__Create subsys=engine_core
extern "C" DECOMP_NOINLINE bool CreateAppSystems_14044AFA0(Group* group)
{
    PrepareSystems_140466C00();
    CoInitialize(nullptr);
    g_pMaterialAPI_14D40B320 = &g_MaterialAPI_1635A6540;
    g_pMaterials_14D40B378 = &g_MaterialAPI_1635A6540;
    g_pSurface_14D40B3B0 = &g_Surface_1641EE770;
    g_pCvar_14D40B300 = &g_Cvar_141F0EC60;
    g_pCvarAlias_14D40B348 = &g_Cvar_141F0EC60;
    g_pMatSystemSurface_14D40B360 = &g_Surface_1641EE770;
    g_pSystem2F8_14D40B2F8 = &g_System2F8_1417320B8;
    g_pStudioRender_14D40B330 = &g_StudioRender_141F073D0;
    g_pStudioAlias_14D40B2E0 = &g_StudioRender_141F073D0;
    g_pSystem310_14D40B310 = &g_System310_14187A8A0;
    g_pSystem388_14D40B388 = &g_System310_14187A8A0;
    g_pDataCache_14D40B368 = &g_DataCache_14172FDA0;
    g_pModelCache_14D40B328 = &g_ModelCache_14172E090;
    g_pSystem338_14D40B338 = &g_System338_141738C08;
    g_pSystem318_14D40B318 = &g_System318_141F10730;
    g_pSystem340_14D40B340 = &g_System340_141F03730;
    g_pVGui_14D40B3C0 = &g_VGui_1641E5740;
    g_pSystem3B8_14D40B3B8 = &g_System3B8_1641E58D0;
    g_pSystem358_14D40B358 = &g_System358_141738AF8;
    g_pSystem3A8_14D40B3A8 = &g_System3A8_141F0ACB0;
    g_pSystem370_14D40B370 = &g_System370_141F0AD10;
    g_pInputSystem_14D40B380 = &g_InputSystem_141878F00;
    g_pSystem350_14D40B350 = &g_System350_141878DC0;
    g_pSystem2E8_14D40B2E8 = &g_System2E8_141733908;
    g_pSystem3A0_14D40B3A0 = &g_System3A0_14187AA40;
    g_pEngineAPI_14D40B2D8 = &g_EngineAPI_141874C40;
    g_pAvi_14D40B308 = &g_Avi_141746EE0;
    g_pSystem2F0_14D40B2F0 = &g_System2F0_160735450;
    if (!g_ServicesInitialized_16981D18C)
    {
        InitServices_140D38D20();
        RegisterServices_140D396D0();
        g_ServicesInitialized_16981D18C = true;
    }

    int api = 1;
    System* cmd = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        cmd = nullptr;
    if (cmd->FindParm("-noshaderapi"))
        api = 2;
    System* materials = &g_MaterialAPI_1635A6540;
    materials->SetShaderAPI(api);
    g_pMaterials_14D40B378->SetShaderAPI(api);
    if (!g_pCvar_14D40B300->Connect(nullptr))
        Error_140464C60("cvar->Connect failed");
    g_pCvar_14D40B300->Init();
    g_pFileSystem_14171A598->Connect(nullptr);
    group->RegisterSystems();
    g_pFileSystem_14171A598->Init();

    if (!g_pInputSystem_14D40B380->Connect(nullptr))
        Error_140464C60("inputSystem->Connect failed");
    if (!g_pMaterials_14D40B378->Connect(nullptr))
        Error_140464C60("materials->Connect failed");
    if (!g_pModelCache_14D40B328->Connect(nullptr))
        Error_140464C60("mdlcache->Connect failed");
    if (!g_pStudioRender_14D40B330->Connect(nullptr))
        Error_140464C60("studioRender->Connect failed");
    if (!g_pAvi_14D40B308->Connect(nullptr))
        Error_140464C60("avi->Connect failed");
    if (!g_pEngineAPI_14D40B2D8->Connect(nullptr))
        Error_140464C60("engineAPI->Connect failed");
    if (!g_pDataCache_14D40B368->Connect(nullptr))
        Error_140464C60("dataCache->Connect failed");
    if (!g_pMatSystemSurface_14D40B360->Connect(nullptr))
        Error_140464C60("matSystemSurface->Connect failed");
    if (!g_pVGui_14D40B3C0->Connect(nullptr))
        Error_140464C60("vgui->Connect failed");

    g_pInputSystem_14D40B380->Init();
    g_pMaterials_14D40B378->Init();
    g_pModelCache_14D40B328->Init();
    g_pStudioRender_14D40B330->Init();
    g_pAvi_14D40B308->Init();
    g_pSystem2F0_14D40B2F0->Init();
    g_pEngineAPI_14D40B2D8->Init();
    if (g_pOptional_14D40B398)
        g_pOptional_14D40B398->Init();
    if (g_pSystem318_14D40B318)
        g_pSystem318_14D40B318->Init();
    g_pSystem310_14D40B310->Init();
    g_pMatSystemSurface_14D40B360->Init();
    g_pVGui_14D40B3C0->Init();
    FinishSystems_1402BAC80();
    PrepareSystems_140466C00();
    return true;
}
} // namespace src_m0

// --- Merged from zqec_delete.cpp ---
namespace src_m1 {
// Engine core: tears down an engine object and destroys its owned member.

extern "C" byte g_Vtable_14136BC08[];
extern "C" void DestroyMember_140480D40(void *);
extern "C" void OpDelete_14117FCF0(void *, size_t);

// @decomp va=0x140470db0 symbol=DeleteObject_140470DB0 status=cleaned name=DeleteObject subsys=engine_core
extern "C" NOINLINE void *DeleteObject_140470DB0(u64 *self, u32 flags)
{
    self[0] = reinterpret_cast<u64>(g_Vtable_14136BC08);
    DestroyMember_140480D40(self + 3);
    if (flags & 1)
        OpDelete_14117FCF0(self, 0x80);
    return self;
}
} // namespace src_m1

// --- Merged from zqec_display.cpp ---
namespace src_m2 {
struct DisplayVar
{
    byte pad[0x58];
    const char *text;
};

// The display callback consumes the second and third argument slots only.

extern "C" u32 g_DisplayFlags_141742F98;
extern "C" DisplayVar *g_DisplayVar_141742FA8;
extern "C" void SetDisplayString_140283860(float, void *, const char *);

// @decomp va=0x140283900 symbol=DispatchDisplayString_140283900 status=cleaned name=CEngineVGui::DispatchDisplayString subsys=engine_core
extern "C" NOINLINE void DispatchDisplayString_140283900(float unused, void *data)
{
    const char *text;
    if (g_DisplayFlags_141742F98 & 0x1000)
        text = "FCVAR_NEVER_AS_STRING";
    else
    {
        text = g_DisplayVar_141742FA8->text;
        if (!text)
            text = "";
    }
    SetDisplayString_140283860(unused, data, text);
}
} // namespace src_m2

// --- Merged from zqec_drain10.cpp ---
namespace src_m3 {
// Engine core: drains pending work items from the job queue.

namespace
{
struct Processor
{
    virtual void Process(int) = 0;
    virtual bool Next(int*) = 0;
    virtual bool Begin() = 0;
    virtual void Finish() = 0;
};
extern "C"
{
    extern volatile long g_Index_1641E4898;
    extern volatile long g_Started_1641E489C;
    extern volatile long g_Active_1641E447C;
    extern volatile long g_Ended_1641E49D0;
    extern volatile long g_Pending_1641E4934;
    extern volatile long g_Cursor_1641E4890;
    extern bool g_Complete_14D40BAD5;
    extern int g_Count_14171C178;
    extern int* g_Status_14D40BAF0;
    extern int g_JobCount_14D40BAF8;
    extern int g_Threads_14171C170;
    extern Processor* g_Processor_14D40BB00;
    void Worker_1404671C0();
    void Worker_1404672C0();
    void* Launch_140462E00(void(*)(), int, int);
    void Prepare_140467380();
    void Wait_140462F70(void*);
}

FORCEINLINE long Reset(volatile long& value, long initial = 0)
{
    _InterlockedExchange(&value, initial);
    return value;
}

FORCEINLINE void ResetCounters()
{
    Reset(g_Index_1641E4898);
    Reset(g_Started_1641E489C);
    Reset(g_Active_1641E447C);
    Reset(g_Ended_1641E49D0);
    g_Complete_14D40BAD5 = false;
    Reset(g_Cursor_1641E4890, Reset(g_Pending_1641E4934));
    memset(g_Status_14D40BAF0, 0, g_Count_14171C178 * sizeof(int));
}
}

// @decomp va=0x140467410 symbol=Finish_140467410 status=cleaned name=Finish subsys=engine_core
extern "C" DECOMP_NOINLINE void Finish_140467410()
{
    const int count = g_Count_14171C178;
    int index = 0;
    if (count > 0)
    {
        const int* status = g_Status_14D40BAF0;
        do
        {
            if (*status)
                break;
            ++index;
            ++status;
        } while (index < count);
    }

    const long pending = g_Pending_1641E4934;
    const long cursor = g_Cursor_1641E4890;
    if (cursor == pending && g_Processor_14D40BB00->Begin())
        g_Processor_14D40BB00->Finish();
}

// @decomp va=0x140467c50 symbol=DrainItems_140467C50 status=cleaned name=DrainItems subsys=engine_core
extern "C" DECOMP_NOINLINE void DrainItems_140467C50(bool parallel)
{
    ResetCounters();
    void* job = Launch_140462E00(Worker_1404672C0, g_JobCount_14D40BAF8, parallel ? g_Threads_14171C170 : 0);
    Prepare_140467380();
    g_Processor_14D40BB00->Begin();
    int item;
    if (g_Processor_14D40BB00->Next(&item))
    {
        do
        {
        } while (g_Processor_14D40BB00->Next(&item));
    }
    Finish_140467410();
    Wait_140462F70(job);
}
} // namespace src_m3

// --- Merged from zqec_draw39.cpp ---
namespace src_m4 {
namespace
{
struct Color { float r, g, b, a; };
struct Settings
{
    byte pad[0x38];
    Color color;
    byte rest[0xf0];
    int modes[3], active;
};
struct Header { byte pad[0xa0]; int bones; };
struct Model { Settings* settings; void *bones, *cache; Header* header; };
#pragma pack(push, 1)
struct Strip
{
    int count, first;
    byte pad[8];
    short bones;
    byte rest[17];
};
#pragma pack(pop)
struct Batch
{
    byte pad[48], data[32];
    int count;
    byte flags;
    Strip* strips;
    void* reserved;
    int* triangles;
    byte rest[16];
};
struct Group { int count; Batch* batches; };
struct Material
{
    struct Methods { void* pad[38]; bool (*Ready)(Material*); }* methods;
};
struct Context
{
    struct Methods
    {
        void* pad[76];
        void (*SetBones)(Context*, int);
        void* gap[27];
        void (*Draw)(Context*, Batch*, void*, byte*, int, int, Color*, int);
        void* rest[36];
        bool (*Bind)(Context*, void*, void*, u16, bool);
    }* methods;
};
}

static FORCEINLINE int DrawBatch(Model* model, Context* ctx, Batch* batch, void*, u16 id, bool flag, Color& color)
{
    if (model->header->bones == 1)
        ctx->methods->SetBones(ctx, 0);
    else if (!ctx->methods->Bind(ctx, model->bones, model->cache, id, flag))
        return 0;
    int triangles = 0;
    for (int j = 0; j < batch->count; ++j)
    {
        Strip* strip = &batch->strips[j];
        if (model->header->bones > 1)
            ctx->methods->SetBones(ctx, strip->bones);
        ctx->methods->Draw(ctx, batch, nullptr, batch->data, strip->first, strip->count, &color, 2);
        triangles += batch->triangles[j];
    }
    return triangles;
}

// @decomp va=0x140452690 symbol=DrawGroup_140452690 status=cleaned name=sub_140452690 subsys=engine_core
extern "C" int DrawGroup_140452690(Model* model, Context* ctx, void* data, Group* group, Material* material, u16 id, bool flag)
{
    void* drawData = data;
    if (material && !material->methods->Ready(material))
        return 0;
    Settings* settings = model->settings;
    int mode = settings->modes[settings->active];
    Color color;
    if (unsigned(mode - 2) > 3)
        color = settings->color;
    else
        color = Color{1,1,1,1};
    int total = 0;
    for (int i = 0; i < group->count; ++i)
    {
        Batch* batch = &group->batches[i];
        if (batch->flags & 16)
            continue;
        total += DrawBatch(model, ctx, batch, drawData, id, flag, color);
    }
    return total;
}
} // namespace src_m4

// --- Merged from zqec_duplicate.cpp ---
namespace src_m5 {
// Engine core: duplicates a null-terminated string via the global allocator.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* unused;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" char* CopyStringBounded_1411BD6D0(char*, const char*, size_t);

FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x140210bd0 symbol=DuplicateEngineString_140210BD0 status=cleaned name=DuplicateEngineString subsys=engine_core
extern "C" DECOMP_NOINLINE char* DuplicateEngineString_140210BD0(const char* source)
{
    const int length = int(strlen(source));
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    const ptrdiff_t bytes = ptrdiff_t(length) + 1;
    auto* copy = static_cast<char*>(allocator->methods->Alloc(allocator, bytes));
    strncpy(copy, source, bytes);
    if (bytes > 0)
        copy[_mm_cvtsi128_si64(_mm_cvtsi64_si128(bytes)) - 1] = '\0';
    return copy;
}
} // namespace src_m5

// --- Merged from zqec_endpoint13.cpp ---
namespace src_m6 {
// Engine core: parses datacenter endpoint entries from KeyValues configuration.

namespace
{
struct KeyValues
{
    byte header[40];
    byte type;
    byte reserved[7];
    KeyValues* next;
    KeyValues* first;
};

struct Address
{
    byte host[20];
    u16 port;
};
struct Endpoint
{
    char display[64], name[64];
    int group;
    Address address;
    byte reserved[26];
};
static_assert(sizeof(Endpoint) == 180, "Endpoint stride");

struct Directory
{
    int count;
    Endpoint entries[128];
    int groups;
    int first[128];
};

extern "C" Directory g_Directory_16068CCC0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int GetInt_1404748F0(KeyValues*, const char*, int);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" bool ParseAddress_140479BF0(Address*, const char*, bool);
extern "C" void ResetRecords_140246800();

static FORCEINLINE KeyValues* Section(KeyValues* key)
{
    while (key && key->type)
        key = key->next;
    return key;
}

static FORCEINLINE void CopyField(char* dst, KeyValues* field)
{
    const char* text = GetString_140474AE0(field, nullptr, "");
    CopyText_1411BD6D0(dst, text, 64);
    dst[63] = 0;
    GetString_140474AE0(field, nullptr, "");
}
}

// @decomp va=0x1402470e0 symbol=LoadEndpoints_1402470E0 status=cleaned name=LoadEndpoints subsys=engine_core
extern "C" DECOMP_NOINLINE bool LoadEndpoints_1402470E0(KeyValues* root)
{
    Directory& dir = g_Directory_16068CCC0;
    dir.groups = 0;
    dir.count = 0;
    int count = 0;
    KeyValues* key = Section(root ? root->first : nullptr);
    for (; key; )
    {
        auto* name = FindKey_1404744E0(key, "name", false);
        auto* display = FindKey_1404744E0(key, "display", false);
        auto* host = FindKey_1404744E0(key, "host", false);
        auto* port = FindKey_1404744E0(key, "port", false);
        if (!host || !port || !name || !display)
        {
            key = Section(key ? key->next : nullptr);
            continue;
        }
        Endpoint& entry = dir.entries[count];
        int number = GetInt_1404748F0(port, nullptr, 0);
        if (ParseAddress_140479BF0(&entry.address, GetString_140474AE0(host, nullptr, ""), true))
        {
            entry.address.port = _rotl16(u16(number), 8);
            CopyField(entry.display, display);
            CopyField(entry.name, name);
            int group = -1;
            for (int i = 0; i < count; ++i)
            {
                Endpoint& prior = dir.entries[i];
                if (!strcmp(prior.name, entry.name))
                {
                    group = prior.group;
                    break;
                }
            }
            if (group == -1)
            {
                dir.first[dir.groups] = count;
                group = dir.groups++;
            }
            entry.group = group;
            if (++count >= 128)
                break;
        }
        key = Section(key ? key->next : nullptr);
    }
    dir.count = count;
    if (count)
    {
        ResetRecords_140246800();
        return true;
    }
    return false;
}
} // namespace src_m6

// --- Merged from zqec_event79.cpp ---
namespace src_m7 {
struct Var
{
    byte pad[0x58];
    const char* text;
    byte unused[12];
    int value;
};
struct EventBuffer
{
    byte storage[24];
    s64 written;
    byte reserved[32];
    int count;
    byte pad[60];
};
struct TimeFields { int fields[9]; };

extern "C" {
extern Var *g_Enabled_1417447E8, *g_Filter_141741788, *g_Limit_141742708;
extern unsigned g_Flags_141741778;
extern bool g_Active_16705B932;
extern EventBuffer g_Buffers_16069BD80[];
const char* Find_140436E40(const char*, const char*);
void Append_14047FCB0(EventBuffer*, const char*);
s64 Time_1411BBD44(s64*);
int Convert_1411BDF08(TimeFields*, const s64*);
size_t Date_1411BCB8C(char*, size_t, const char*, TimeFields*);
int Format_14047CBE0(char*, size_t, const char*, ...);
void Flush_140274200(int);
}

// @decomp va=0x140273f70 symbol=LogEvent_140273F70 status=cleaned name=LogEvent_140273F70 subsys=engine_core
extern "C" DECOMP_NOINLINE void LogEvent_140273F70(int channel, const char* name, const char* core, const char* extra)
{
    EventBuffer* buffer = reinterpret_cast<EventBuffer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)&g_Buffers_16069BD80[channel])));
    if (!g_Enabled_1417447E8->value && !g_Active_16705B932)
        return;
    const char* filter = (g_Flags_141741778 & 0x1000) ? "FCVAR_NEVER_AS_STRING" :
        (g_Filter_141741788->text ? g_Filter_141741788->text : "");
    if (Find_140436E40(filter, name))
        return;
    if (g_Buffers_16069BD80[channel].count > 0)
        Append_14047FCB0(buffer, ",");

    s64 now;
    Time_1411BBD44(&now);
    s64 timestamp = now;
    struct { TimeFields fields; alignas(8) char escaped[128]; } local;
    Convert_1411BDF08(&local.fields, &timestamp);
    char date[128];
    Date_1411BCB8C(date, sizeof(date), "%Y-%m-%dT%H:%M:%S", &local.fields);

    char* escaped = local.escaped;
    char* dest = escaped;
    for (; *name; ++name)
    {
        char c = *name;
        if (c == '\\' || c == '"')
        {
            if (dest >= escaped + 126) break;
            *dest++ = '\\';
        write:
            *dest++ = c;
        }
        else if (c == '\r')
        {
            if (dest >= escaped + 126) break;
            dest[0] = '\\';
            dest[1] = 'r';
            dest += 2;
        }
        else if (c == '\n')
        {
            if (dest >= escaped + 126) break;
            dest[0] = '\\';
            dest[1] = 'n';
            dest += 2;
        }
        else
        {
            if (dest == escaped + 127) break;
            goto write;
        }
    }
    *dest = 0;
    char header[1024];
    Format_14047CBE0(header, sizeof(header), "{\"core\":{\"s\":%d,\"ts_event\":\"%s\",\"en\":\"%s\",\"et\":\"%s\"",
        g_Buffers_16069BD80[channel].count, date, escaped, channel == 1 ? "server" : "client");
    Append_14047FCB0(buffer, header);
    if (*core)
    {
        Append_14047FCB0(buffer, ",");
        Append_14047FCB0(buffer, core);
    }
    Append_14047FCB0(buffer, "}");
    ++g_Buffers_16069BD80[channel].count;
    if (*extra)
    {
        Append_14047FCB0(buffer, ",");
        Append_14047FCB0(buffer, extra);
    }
    Append_14047FCB0(buffer, "}");
    if ((g_Buffers_16069BD80[channel].written ? g_Buffers_16069BD80[channel].written - 1 : 0) > g_Limit_141742708->value)
        Flush_140274200(channel);
}
} // namespace src_m7

// --- Merged from zqec_file12.cpp ---
namespace src_m8 {
// Engine core: formats a launch command line string for a given file name.

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void CopyText(char* out, const char* text, ptrdiff_t size)
{
    CopyText_1411BD6D0(out, text, size);
    if (size > 0)
        out[size - 1] = 0;
}

static FORCEINLINE void FileBase(const char* path, char* out, ptrdiff_t capacity)
{
    if (*path)
    {
        ptrdiff_t length = strlen(path);
        ptrdiff_t last = length - 1;
        while (last && path[last] != '.' && (path[last] != '\\' && path[last] != '/'))
            --last;
        if (path[last] != '.')
            last = length - 1;
        else
            --last;

        ptrdiff_t first = length - 1;
        while (first >= 0 && (path[first] != '\\' && path[first] != '/'))
            --first;
        if (first < 0 || (path[first] != '\\' && path[first] != '/'))
            first = 0;
        else
            ++first;
        ptrdiff_t size = _mm_cvtsi128_si64(_mm_cvtsi64_si128(last - first)) + 2;

        CopyText(out, path + first, size < capacity ? size : capacity);
    }
    else
        *out = 0;
}

FORCEINLINE const char* FileExtension(const char* path)
{
    if (!path || !*path)
        return path;

    const char* extension = path + strlen(path) - 1;
    while (extension != path && extension[-1] != '.')
        --extension;

    if (extension == path || *extension == '\\' || *extension == '/')
        return nullptr;

    return extension;
}

namespace
{
struct Rule
{
    const char* extension;
    const char* command;
};
struct CommandLine
{
    struct Methods
    {
        void* reserved[11];
        int (*FindParm)(CommandLine*, const char*);
    }* methods;
};
extern "C"
{
    extern Rule g_Rules_141716E20[3];
    extern bool g_Ready_167208B0D;
    extern CommandLine g_CommandLine_141F07600;
    extern char g_Command_16992C820[512];
    char* LowerCase_1411C1878(char*);
    const char* FormatTemp_140210860(const char*, ...);
    int Format_14047CBE0(char*, size_t, const char*, ...);
}
}

// @decomp va=0x14020d760 symbol=CommandForFile_14020D760 status=cleaned name=CommandForFile subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CommandForFile_14020D760(const char* name)
{
    const char* result = nullptr;
    char path[512];
    CopyText(path, name, sizeof(path));
    for (char* p = path; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            *p = '\\';
    }
    LowerCase_1411C1878(path);
    const char* ext = FileExtension(path);
    if (!ext)
        return nullptr;

    for (Rule* rule = g_Rules_141716E20; intptr_t(rule) < intptr_t(g_Rules_141716E20 + 3); ++rule)
    {
        if (!strcmp(ext, rule->extension + 1))
        {
            CommandLine* cmd = &g_CommandLine_141F07600;
            if (!g_Ready_167208B0D)
                cmd = nullptr;
            if (!cmd->methods->FindParm(cmd, FormatTemp_140210860("+%s", rule->command)))
            {
                CopyText(g_Command_16992C820, path, sizeof(path));
                FileBase(g_Command_16992C820, path, sizeof(path));
                Format_14047CBE0(g_Command_16992C820, sizeof(path), "%s %s", rule->command, path);
                result = g_Command_16992C820;
                break;
            }
        }
    }
    return result;
}
} // namespace src_m8

// --- Merged from zqec_file12b2.cpp ---
namespace src_m9 {
// Engine core: formats a launch command line string for a given file name.

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void CopyText(char* out, const char* text, ptrdiff_t size)
{
    CopyText_1411BD6D0(out, text, size);
    if (size > 0)
        out[size - 1] = 0;
}

static FORCEINLINE void FileBase(const char* path, char* out, ptrdiff_t capacity)
{
    if (*path)
    {
        ptrdiff_t length = strlen(path);
        ptrdiff_t last = length - 1;
        while (last && path[last] != '.' && (path[last] != '\\' && path[last] != '/'))
            --last;
        if (path[last] != '.')
            last = length - 1;
        else
            --last;

        ptrdiff_t first = length - 1;
        while (first >= 0 && (path[first] != '\\' && path[first] != '/'))
            --first;
        if (first < 0 || (path[first] != '\\' && path[first] != '/'))
            first = 0;
        else
            ++first;
        ptrdiff_t size = _mm_cvtsi128_si64(_mm_cvtsi64_si128(last - first)) + 2;

        CopyText(out, path + first, size < capacity ? size : capacity);
    }
    else
        *out = 0;
}

FORCEINLINE const char* FileExtension(const char* path)
{
    if (!path || !*path)
        return path;

    const char* extension = path + strlen(path) - 1;
    while (extension != path && extension[-1] != '.')
        --extension;

    if (extension == path || *extension == '\\' || *extension == '/')
        return nullptr;

    return extension;
}

namespace
{
struct Rule
{
    const char* extension;
    const char* command;
};
struct CommandLine
{
    struct Methods
    {
        void* reserved[11];
        int (*FindParm)(CommandLine*, const char*);
    }* methods;
};
extern "C"
{
    extern Rule g_Rules_14171BC40[3];
    extern bool g_Ready_167208B0D;
    extern CommandLine g_CommandLine_141F07600;
    extern char g_Command_16A185D30[512];
    char* LowerCase_1411C1878(char*);
    const char* FormatTemp_14044B9F0(const char*, ...);
    int Format_14047CBE0(char*, size_t, const char*, ...);
}
}

// @decomp va=0x14044baa0 symbol=CommandForFile_14044BAA0 status=cleaned name=CommandForFile subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CommandForFile_14044BAA0(const char* name)
{
    const char* result = nullptr;
    char path[512];
    CopyText(path, name, sizeof(path));
    for (char* p = path; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            *p = '\\';
    }
    LowerCase_1411C1878(path);
    const char* ext = FileExtension(path);
    if (!ext)
        return nullptr;

    --ext;
    for (Rule* rule = g_Rules_14171BC40; intptr_t(rule) < intptr_t(g_Rules_14171BC40 + 3); ++rule)
    {
        if (!strcmp(ext, rule->extension))
        {
            CommandLine* cmd = &g_CommandLine_141F07600;
            if (!g_Ready_167208B0D)
                cmd = nullptr;
            if (!cmd->methods->FindParm(cmd, FormatTemp_14044B9F0("+%s", rule->command)))
            {
                CopyText(g_Command_16A185D30, path, sizeof(path));
                FileBase(g_Command_16A185D30, path, sizeof(path));
                Format_14047CBE0(g_Command_16A185D30, sizeof(path), "%s %s", rule->command, path);
                result = g_Command_16A185D30;
                break;
            }
        }
    }
    return result;
}
} // namespace src_m9

// --- Merged from zqec_find.cpp ---
namespace src_m10 {
// Engine core: searches an indexed red-black tree for a matching node.

namespace EngineIndexLookup {
struct Key { u8 data[32]; };
struct Node {
    int left, right, parent, color;
    Key key;
};
struct Tree {
    bool (*less)(const Key*, const Key*);
    Node* nodes;
    u8 reserved[16];
    int root;
};
extern "C" Node* RBTree_Links32_14026B570(Tree*, int);
}
using namespace EngineIndexLookup;

// @decomp va=0x140269990 symbol=FindIndexNode_140269990 status=cleaned name=FindIndexNode subsys=engine_core
extern "C" DECOMP_NOINLINE int FindIndexNode_140269990(Tree* tree, const Key* key)
{
    int index = tree->root;
    while (index != -1)
    {
        if (tree->less(key, &tree->nodes[index].key))
            index = RBTree_Links32_14026B570(tree, index)->left;
        else if (tree->less(&tree->nodes[index].key, key))
            index = RBTree_Links32_14026B570(tree, index)->right;
        else
            break;
    }
    return index;
}
} // namespace src_m10

// --- Merged from zqec_flagcallback.cpp ---
namespace src_m11 {
// Engine core: enqueues a flagged callback onto the queued render command buffer.

struct CommandBuffer
{
    void *pad;
    byte *data;
    u32 writePosition;
};

extern "C" int (*IsQueued_14C1DF2F8)();
extern "C" CommandBuffer *(*BeginCommand_14C1DF318)(void (*)(CommandBuffer *), u32, u32);
extern "C" void (*EndCommand_14C1DF328)(u32);
extern "C" void ReadCommand_14029FC30(CommandBuffer *);

// @decomp va=0x14029a890 symbol=QueueCallback_14029A890 status=cleaned name=QueueCallbackWithFlag subsys=engine_core
extern "C" NOINLINE void QueueCallback_14029A890(void (*callback)(byte, void *, int), byte flag, void *data, int index)
{
    struct Command
    {
        void (*execute)(byte, void *, int);
        byte flag;
        void *data;
        int index;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_14029FC30, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = callback;
    cmd->flag = flag;
    cmd->data = data;
    cmd->index = index;
    EndCommand_14C1DF328(sizeof(Command));
}
} // namespace src_m11
