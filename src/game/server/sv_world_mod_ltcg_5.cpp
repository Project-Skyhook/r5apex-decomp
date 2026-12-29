// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <cstring>
#include <intrin.h>

// --- Merged from zqsl_serverscripts.cpp ---
namespace src_m0 {
namespace
{
struct Count { int count; unsigned extra; };
struct Document;
struct Pool
{
    void* allocator;
    void (*release)(Pool*, Document*);
};
struct VM
{
    byte pad[0x60];
    void* context;
};
struct Scripts
{
    byte pad[8];
    VM* vm;
    byte reserved[0x28];
    int type;
};
struct Variable { byte pad[0x58]; const char* text; };
extern "C" {
extern Variable* g_Map_14D4EC368;
extern Scripts* g_Scripts_14D4EA680;
extern char g_LevelName_16A31CDC0[64];
extern bool g_Reset_14D4E6FBA;
extern bool g_HasLevel_14D4EA6AC[];
extern bool g_Missing_14D4EA6CC[];
extern Pool g_Pool_14171C180;

int Format_14047CBE0(char*, size_t, const char*, ...);
Document* Load_140C957E0(const char*);
void Error_140464C60(const char*, ...);
void Prepare_140C45700(int, Document*);
void Gather_140C958E0(int, const char*, Document*, const char**, int*, const char**, int);
bool Run_140C454B0(Scripts*, int, const char**, int);
void FreeValue_140444890(Document*, Pool*);
void Clean_1410656A0(VM*);
void Finish_140B34FF0(void*);
}
}

// @decomp va=0x140c45770 symbol=LoadScripts_140C45770 status=cleaned name=LoadScripts subsys=server_and_world
extern "C" DECOMP_NOINLINE bool LoadScripts_140C45770(Count param)
{
    Scripts* self = g_Scripts_14D4EA680;
    g_Reset_14D4E6FBA = false;
    int type = self->type;
    const char* name = g_Map_14D4EC368->text;
    strncpy(g_LevelName_16A31CDC0, name ? name : "", 64);
    g_LevelName_16A31CDC0[63] = 0;
    _strlwr(g_LevelName_16A31CDC0);
    char level[128];
    Format_14047CBE0(level, sizeof(level), "%s%s.rson", "scripts/levels/", g_LevelName_16A31CDC0);
    const char* path = "scripts/vscripts/scripts.rson";
    Document* base = Load_140C957E0(path);
    if (!base)
        Error_140464C60("Could not open %s\n", path);
    Document* extra = nullptr;
    if (type != 2)
        extra = Load_140C957E0(level);
    int& count = param.count;
    count = 0;
    const char* files[1024];
    Prepare_140C45700(type, base);
    Gather_140C958E0(type, path, base, files, &count, nullptr, 0);
    int baseCount = count;
    bool success = Run_140C454B0(self, type, files, baseCount);
    g_HasLevel_14D4EA6AC[type] = false;
    g_Missing_14D4EA6CC[type] = false;
    if (success && type != 2)
    {
        count = 0;
        if (extra)
        {
            g_HasLevel_14D4EA6AC[type] = true;
            Prepare_140C45700(type, extra);
            const char* levelFiles[1024];
            Gather_140C958E0(type, level, extra, levelFiles, &count, files, baseCount);
            success = Run_140C454B0(self, type, levelFiles, count);
        }
        else
            g_Missing_14D4EA6CC[type] = true;
    }
    if (extra)
    {
        FreeValue_140444890(extra, &g_Pool_14171C180);
        g_Pool_14171C180.release(&g_Pool_14171C180, extra);
    }
    FreeValue_140444890(base, &g_Pool_14171C180);
    if (base)
        g_Pool_14171C180.release(&g_Pool_14171C180, base);
    Clean_1410656A0(self->vm);
    if (success)
        Finish_140B34FF0(self->vm->context);
    return success;
}
} // namespace src_m0

// --- Merged from zqsw_alt_0x140d55c40.cpp ---
namespace src_m1 {
// Server: CServerGameDLL game initialization (executes game.cfg).
namespace GameInit
{
struct Globals { double realtime; char pad[8]; float curtime; };
struct Engine { void** methods; };
extern Engine* g_Engine_14D4EC388;
extern Globals* gpGlobals_14D4EC368;
extern float g_StartTime_14D4ECC28;
extern float g_StartRealTime_14D4ECC2C;
extern float g_Elapsed_14D4ECC30;
}
using namespace GameInit;

// @decomp va=0x140d55c40 symbol=ServerGameInit status=cleaned name=CServerGameDLL::GameInit subsys=server_and_world
extern "C" bool ServerGameInit(void*)
{
    using Command = void (*)(Engine*, const char*);
    using Execute = void (*)(Engine*);
    reinterpret_cast<Command>(g_Engine_14D4EC388->methods[0xb8 / 8])(g_Engine_14D4EC388, "exec game.cfg\n");
    reinterpret_cast<Execute>(g_Engine_14D4EC388->methods[0xc8 / 8])(g_Engine_14D4EC388);
    g_Elapsed_14D4ECC30 = 0;
    float time = gpGlobals_14D4EC368->curtime;
    double realtime = gpGlobals_14D4EC368->realtime;
    g_StartTime_14D4ECC28 = time;
    g_StartRealTime_14D4ECC2C = float(realtime);
    return true;
}
} // namespace src_m1

// --- Merged from zqsw_alt_0x140d560a0.cpp ---
namespace src_m2 {
// Server: executes the server update tick helper.
namespace ServerUpdate
{
struct State { char pad[0x28]; unsigned char active; };
extern State* g_State_1634F13D8;
extern bool g_Updating_14D4E6F1B;
extern void Update_140CFDCC0();
}
using namespace ServerUpdate;

// @decomp va=0x140d560a0 symbol=RunServerUpdate status=cleaned name=RunServerUpdate subsys=server_and_world
extern "C" void RunServerUpdate()
{
    State* state = g_State_1634F13D8;
    if (state)
    {
        bool previous = g_Updating_14D4E6F1B;
        unsigned char active = state->active;
        state->active &= ~1;
        g_Updating_14D4E6F1B = true;
        Update_140CFDCC0();
        state->active ^= (state->active ^ active) & 1;
        g_Updating_14D4E6F1B = previous;
    }
}
} // namespace src_m2

// --- Merged from zqsw_alt_0x140e2c8a0.cpp ---
namespace src_m3 {
// Server: ends an active CTriggerCamera view sequence.

namespace TriggerCamera
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
using Entity = byte;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
struct Slot { byte* entity; u32 serial; byte pad[36]; };
extern Slot slots_14241F1A8[];
struct Globals { byte pad[16]; float time; };
extern Globals* globals_14D4EC368;
extern float zero_167215070[3];
extern void SetView_140DD4540(byte*, byte*, bool);
extern void SetSolidFlags_140B72A90(byte*, u32);
extern void RestoreMode_140B60A40(byte*, byte);
extern void SetVelocity_140D026B0(byte*, const float*);

struct Handle
{
    u32 value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[index()];
        return slot.serial == value >> 16 ? slot.entity : nullptr;
    }
};
static FORCEINLINE void RemoveFlag(u32* field, u32 mask)
{
    u32 next = *field & ~mask;
    if (*field != next)
    {
        byte* entity = reinterpret_cast<byte*>(field) - 0x234;
        using Notify = void (*)(byte*, u32*);
        (*reinterpret_cast<Notify**>(entity))[223](entity, field);
        *field = next;
    }
}
}
using namespace TriggerCamera;



// @decomp va=0x140e2c8a0 symbol=EndCamera_140E2C8A0 status=cleaned name=CTriggerCamera::EndCamera subsys=server_and_world
extern "C" DECOMP_NOINLINE void EndCamera_140E2C8A0(byte* self)
{
    Handle& owner = *reinterpret_cast<Handle*>(self + 0xb10);
    if (owner.Get())
    {
        byte* player = owner.Get();
        if (reinterpret_cast<Handle*>(player + 0x6bf4)->Get() == self)
        {
            SetView_140DD4540(player, nullptr, true);
            if (self[0xb7d] == player[0x499])
            {
                u32& flags = *reinterpret_cast<u32*>(self + 0x5b4);
                if ((byte(flags >> 5) & 1) && !(self[0xb80] & 4))
                {
                    byte* collision = player + 0x328;
                    SetSolidFlags_140B72A90(collision, *reinterpret_cast<u32*>(collision + 0x28) & ~4u);
                }
                if ((byte(flags >> 2) & 1) && !(self[0xb84] & 16))
                    RemoveFlag(reinterpret_cast<u32*>(player + 0x234), 16);
                RestoreMode_140B60A40(owner.Get(), self[0xb7c]);
            }
        }
    }
    Globals* globals = globals_14D4EC368;
    *reinterpret_cast<int*>(self + 0xb48) = 0;
    *reinterpret_cast<float*>(self + 0xb2c) = globals->time;
    *reinterpret_cast<void**>(self + 0x38) = nullptr;
    Variant value;
    Fire_140D0D140(reinterpret_cast<Output*>(self + 0xb88), value, self, self, 0);
    SetVelocity_140D026B0(self, zero_167215070);
}
} // namespace src_m3

// --- Merged from zqsw_game_text.cpp ---
namespace src_m4 {
// Server world: parses KeyValues properties (such as color/color2) for CGameText.

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" int ToInt_1411ADD80(const char*);

static DECOMP_NOINLINE void StringToInt4_14047D7F0(int* values, int, const char* input)
{
    char text[128];
    CopyText_1411BD6D0(text, input, sizeof(text));
    text[127] = 0;
    char* cursor = text;
    char* start = text;
    ptrdiff_t i;
    for (i = 0; i < 4; ++i)
    {
        values[i] = ToInt_1411ADD80(start);
        while (*cursor && *cursor != ' ')
            ++cursor;
        if (!*cursor)
            break;
        start = ++cursor;
    }
    for (++i; i < 4; ++i)
        values[i] = 0;
}
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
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
extern "C" bool BaseKey_140B5B2E0(byte*, const char*, const char*);

// @decomp va=0x140d69690 symbol=GameTextKey_140D69690 status=cleaned name=CGameText::vfunc_27 subsys=server_and_world
extern "C" bool GameTextKey_140D69690(byte* self, const char* key, const char* value)
{
    int rgba[4];
    if (!Compare_140466D30(key, "color"))
    {
        StringToInt4_14047D7F0(rgba, 4, value);
        for (int i = 0; i < 4; ++i)
            self[0xb44 + i] = byte(rgba[i]);
        return true;
    }
    if (!Compare_140466D30(key, "color2"))
    {
        StringToInt4_14047D7F0(rgba, 4, value);
        for (int i = 0; i < 4; ++i)
            self[0xb48 + i] = byte(rgba[i]);
        return true;
    }
    return BaseKey_140B5B2E0(self, key, value);
}
} // namespace src_m4

// --- Merged from zqsw_restoreclass.cpp ---
namespace src_m5 {
// Restore an entity from its network class name, reserving a free slot for players.

namespace RestoreClass
{
struct Entity
{
    byte pad[0x58];
    short slot;
    byte gap[0x78 - 0x5a];
    const char* name;
};
struct Result { void* methods; Entity* entity; };
struct Factory
{
    virtual void Reserved() = 0;
    virtual Result* Create(const char*) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual const char* Lookup(const char*) = 0;
};
struct Engine
{
    struct Table
    {
        byte pad[0x1f0];
        bool (*Check)(Engine*, int);
    }* v;
};
struct Slots { byte pad[0x40]; short flags[0x4000]; };
struct Globals { byte pad[0x78]; Slots* data; };
struct Setting { byte pad[0x6c]; int enabled; };
extern "C" Globals* globals_14D4EC368;
extern "C" Engine* engine_14D4EC388;
extern "C" Setting* setting_1423CB108;
extern "C" bool restoring_14D4EBF4D;
extern "C" short requested_14172A654;
extern "C" short forced_141725748;
extern "C" const char* skip_14131B610[];
extern "C" Factory* Factory_140E36520();
extern "C" void Register_140D37B30(int, Entity*);
extern "C" void Setup_140CCCE10(Entity*);
extern "C" bool Check_140D54FE0(const char*);
extern "C" void Spawn_140E39180(Entity*);
// The optimized registration call passes only the entity in RDX.
static DECOMP_NOINLINE void Register(int, Entity* entity)
{
    Register_140D37B30(-1, entity);
}
static FORCEINLINE Entity* Create(const char* name)
{
    Result* result = Factory_140E36520()->Create(name);
    forced_141725748 = -1;
    return result ? result->entity : nullptr;
}
// Preserve the pointer live ranges around the slot and classname checks.
template<typename T> static FORCEINLINE T* Ptr(T* p)
{
    u64 address;
    _addcarry_u64(0, 0, u64(p), &address);
    return (T*)address;
}
}
using namespace RestoreClass;

// @decomp va=0x140d5e800 symbol=RestoreClass_140D5E800 status=cleaned name=CServerGameEnts::vfunc_21 subsys=server_and_world
extern "C" DECOMP_NOINLINE int RestoreClass_140D5E800(void*, const char* name)
{
    if (!strcmp(name, "CPlayer"))
    {
        for (int i = 0; i < 0x4000; ++i)
        {
            if (globals_14D4EC368->data->flags[short(i)])
                continue;
            restoring_14D4EBF4D = true;
            requested_14172A654 = short(i);
            Entity* player = nullptr;
            Result* result = Factory_140E36520()->Create("player");
            forced_141725748 = -1;
            if (result)
            {
                player = result->entity;
                Register(-1, player);
            }
            // The player factory is assumed to succeed on this path.
            if (engine_14D4EC388->v->Check(engine_14D4EC388, Ptr(player)->slot - 1))
                Setup_140CCCE10(player);
            restoring_14D4EBF4D = false;
            return u16(i);
        }
        return -1;
    }
    const char* classname = Factory_140E36520()->Lookup(name);
    restoring_14D4EBF4D = true;
    short slot = -1;
    Entity* other = classname ? Create(classname) : nullptr;
    other = Ptr(other);
    if (other && setting_1423CB108->enabled)
    {
        const char* text = other->name ? other->name : "";
        if (!Check_140D54FE0(text))
        {
            unsigned i = 0;
            for (const char* test; (test = skip_14131B610[i]) != nullptr; )
            {
                if (!strcmp(test, text))
                    goto skip;
                ++i;
            }
            Spawn_140E39180(other);
        }
    }
skip:
    restoring_14D4EBF4D = false;
    if (other) slot = other->slot;
    return u16(slot);
}
} // namespace src_m5

// --- Merged from zqsw_tree40.cpp ---
namespace src_m6 {
// Allocates and initializes a 40-byte red-black tree record.

namespace
{
struct Allocator
{
    virtual void* Reserved0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void* Reserved2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Node
{
    u16 left, right, parent, color;
    u64 data[4];
};
struct Tree
{
    u64 reserved;
    Node* memory;
    s64 capacity;
    s64 growSize;
    u16 root, size, firstFree, lastAllocated;
    Node* nodes;

    FORCEINLINE void Grow()
    {
        s64 grow = growSize;
        if (grow < 0)
            return;
        s64 requested = capacity + 1;
        s64 count = capacity;
        if (grow)
        {
            s64 current = requested - 1;
            count = current - current % grow + grow;
        }
        else
        {
            if (!count)
                count = 1;
            while (count < requested)
                count *= 2;
        }
        if (u16(count) < requested)
        {
            if (u16(count) == 0 && requested <= 0xffff)
                --count;
            else
            {
                if (u16(requested) != requested)
                    return;
                while (u16(count) < requested)
                    count = (count + requested) / 2;
            }
        }
        capacity = count;
        if (memory)
        {
            if (!g_MemAlloc_14D40B538)
                g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_MemAlloc_14D40B538->Reallocate(memory, capacity * sizeof(Node)));
        }
        else
        {
            size_t bytes = count * sizeof(Node);
            if (!g_MemAlloc_14D40B538)
                g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_MemAlloc_14D40B538->Allocate(bytes));
        }
    }

    struct Iterator
    {
        u16 index;
        FORCEINLINE Iterator(u16 value) : index(value) {}
    };
    FORCEINLINE bool IsValid(const Iterator& it) const
    {
        return it.index < u16(capacity);
    }
    FORCEINLINE Iterator After(const Iterator& it) const
    {
        u16 index = it.index;
        ++index;
        return IsValid(index) ? Iterator(index) : Iterator(0xffff);
    }
    FORCEINLINE Iterator First() const
    {
        return IsValid(0) ? Iterator(0) : Iterator(0xffff);
    }
    FORCEINLINE Iterator NextIndex() const
    {
        return IsValid(lastAllocated) ? After(lastAllocated) : First();
    }
};
}

// @decomp va=0x140d287b0 symbol=AllocateTreeRecord_140D287B0 status=cleaned name=AllocateTreeRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 AllocateTreeRecord_140D287B0(Tree* tree)
{
    u16 index;
    if (tree->firstFree == 0xffffu)
    {
        Tree::Iterator next = tree->NextIndex();
        if (!tree->IsValid(next))
        {
            tree->Grow();
            next = tree->NextIndex();
        }
        tree->lastAllocated = next.index;
        index = tree->lastAllocated;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    _ReadWriteBarrier();
    const size_t offset = static_cast<size_t>(index) * sizeof(Node);
    byte* storage = reinterpret_cast<byte*>(tree->memory);
    Node& node = *reinterpret_cast<Node*>(storage + offset);
    node.data[0] = 0;
    node.data[1] = 0;
    node.data[2] = 0;
    node.data[3] = 0;
    tree->nodes = tree->memory;
    return index;
}
} // namespace src_m6

// --- Merged from zqsworld_modelattachments.cpp ---
namespace src_m7 {
// Refresh the model attachment, pose parameter, and focus bone indices.

namespace PlayerModelAttachments
{
struct Model { void* reserved; void* header; };
struct Animation
{
    byte pad[0x140];
    int sequence;
};
struct Player
{
    void** methods;
    byte pad[0xde - 8];
    short modelIndex;
    byte gap[0xfd8 - 0xe0];
    Model* model;
    byte gap2[0x178c - 0xfe0];
    int heldAttachment;
    int alternateAttachment;
    byte gap3[0x5a78 - 0x1794];
    int rightHand;
    int leftHand;
    int headFocus;
    int chestFocus;
    byte gap4[0x6c84 - 0x5a88];
    int pitchParameter;
    byte gap5[0x7238 - 0x6c88];
    Animation* animation;
};
struct Models
{
    struct Table
    {
        void* reserved;
        void* (*Get)(Models*, int);
    }* table;
};
extern "C" Models* models_14D4EC360;
extern "C" void ResetModel_140CC9790(Player*);
extern "C" void ApplyAnimationGroup_140DD8480(Player*, int, int);
extern "C" void InitializeView_140BE1E40(Player*);
extern "C" void LoadModel_140B4F170(Player*);
extern "C" void UpdatePlayerModel_140B528E0(Player*);
extern "C" int FindPoseImpl_140CC6DD0(void*, Model*, const char*);
extern "C" int FindBone_1401D7070(Model*, const char*);

static DECOMP_NOINLINE int FindPose_140CC6DD0(void*, Model* model, const char* name)
{
    return FindPoseImpl_140CC6DD0(nullptr, model, name);
}

static FORCEINLINE Model* ModelHeader(Player* player)
{
    if (!player->model && models_14D4EC360->table->Get(models_14D4EC360, player->modelIndex))
        LoadModel_140B4F170(player);
    Model* model = player->model;
    if (!model || !model->header)
        return nullptr;
    return model;
}

static FORCEINLINE int Bone(Player* player, Model*& model, const char* name)
{
    if (!model && models_14D4EC360->table->Get(models_14D4EC360, player->modelIndex))
        LoadModel_140B4F170(player);
    model = player->model;
    if (!model || !model->header)
        return 0;
    int index = FindBone_1401D7070(model, name);
    model = player->model;
    return index + 1;
}
}
using namespace PlayerModelAttachments;

// @decomp va=0x140dbc080 symbol=RefreshPlayerModelAttachments_140DBC080 status=cleaned name=CPlayer::vfunc_9 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RefreshPlayerModelAttachments_140DBC080(Player* player)
{
    ResetModel_140CC9790(player);

    using FindAttachment = int (*)(Player*, const char*);
    player->heldAttachment = reinterpret_cast<FindAttachment>(player->methods[0x1b0 / 8])(player, "PROPGUN");
    player->alternateAttachment = reinterpret_cast<FindAttachment>(player->methods[0x1b0 / 8])(player, "PROPGUN_ALT");
    if (player->animation && player->animation->sequence > -1)
        ApplyAnimationGroup_140DD8480(player, 0x16, -1);
    InitializeView_140BE1E40(player);
    Model* body = ModelHeader(player);
    // Keep the name argument at the optimized pose lookup call site.
    u64 poseName;
    _addcarry_u64(0, 0, reinterpret_cast<u64>("body_pitch"), &poseName);
    player->pitchParameter = FindPose_140CC6DD0(player, body, reinterpret_cast<const char*>(poseName));
    UpdatePlayerModel_140B528E0(player);
    Model* model = player->model;
    player->rightHand = Bone(player, model, "R_HAND");
    player->leftHand = Bone(player, model, "L_HAND");
    player->chestFocus = Bone(player, model, "CHESTFOCUS");
    player->headFocus = Bone(player, model, "HEADFOCUS");
}
} // namespace src_m7
