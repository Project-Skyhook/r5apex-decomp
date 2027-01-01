#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/platform.h"

namespace SoundscapeManifest
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Free(void*);
    virtual int Symbol(const char*, bool);
    virtual const char* GetName(int);
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int GetSymbol(int*, const char*, bool);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    void* string;
    void* wideString;
    void* value;
    byte reserved[8];
    union
    {
        int flags;
        struct { byte type, options; u16 nameHigh; };
    };
    Key* peer;
    static FORCEINLINE Key* Next(Key* key) { return key ? key->peer : nullptr; }
    Key* child;
    Key* chain;
    void* data;

    static void* operator new(size_t size) noexcept
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->Alloc(int(size));
    }

    FORCEINLINE Key(const char* name)
    {
        symbol = 0;
        nameLow = 0;
        flags = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        string = nullptr;
        wideString = nullptr;
        value = nullptr;
        int id = -1;
        int exactInput = reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetSymbol(&id, name, true);
        unsigned exactBits;
        _addcarry_u32(0, static_cast<unsigned>(exactInput), 0, &exactBits);
        int exact = static_cast<int>(exactBits);
        symbol = id;
        nameLow = exact;
        nameHigh = exact >> 8;
    }
};

struct Soundscapes
{
    byte pad[0x18];
    void* map;
    int count;
    byte reserved[0x24];
    int current;
};
extern byte* fileSystem_14D4ECC48;
extern void Destroy_140473210(Key*);

static FORCEINLINE const char* Name(Key* key)
{
    return reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetName((key->nameHigh << 8) | key->nameLow);
}
struct Globals { byte pad[0x58]; const char* map; };
extern const char empty_141324120[];
extern Globals* globals_14D4EC368;
extern const char* Format_140E38E30(const char*, ...);
extern int Compare_140466D30(const char*, const char*);
extern const char* Read_140474AE0(Key*, const char*, const char*);
extern void AddSoundscapeFile_140E0A040(Soundscapes*, const char*);
extern void Warning_140464C60(const char*, ...);
}
using namespace SoundscapeManifest;
// @decomp va=0x140e0a230 size=551 symbol=LoadSoundscapes_140E0A230 status=cleaned name=CSoundscapeSystem::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool LoadSoundscapes_140E0A230(Soundscapes* __restrict self)
{
    self->count = 0;
    const char* map = globals_14D4EC368->map ? globals_14D4EC368->map : empty_141324120;
    self = PointerOps::ThroughSimd(self);
    const char* extra = nullptr;
    if (map && *map) extra = Format_140E38E30("scripts/soundscapes_%s.txt", map);

    const char* manifest = "scripts/audio/audio_soundscapes_manifest.txt";
    Key* root = new Key(manifest);
    using Load = bool (*)(byte*, Key*, int, const char*, const char*);
    if ((*reinterpret_cast<Load**>(fileSystem_14D4ECC48))[65](fileSystem_14D4ECC48, root, 2, manifest, "GAME"))
    {
        for (Key* key = root ? root->child : nullptr; key; key = key->peer)
        {
            self = PointerOps::ThroughSimd(self);
            if (!Compare_140466D30(Name(key), "file"))
            {
                AddSoundscapeFile_140E0A040(self, Read_140474AE0(key, nullptr, ""));
                if (extra)
                {
                    const char* file = Read_140474AE0(key, nullptr, "");
                    if (!Compare_140466D30(file, extra))
                        extra = nullptr;
                }
            }
        }
        using Exists = bool (*)(byte*, const char*, const char*);
        if (extra && (*reinterpret_cast<Exists**>(fileSystem_14D4ECC48 + 8))[10](fileSystem_14D4ECC48 + 8, extra, nullptr))
            AddSoundscapeFile_140E0A040(self, extra);
    }
    else
        Warning_140464C60("Unable to load manifest file '%s'\n", manifest);
    if (root)
    {
        Destroy_140473210(root);
        reinterpret_cast<System*>(g_KeyValues_141F105C0)->Free(root);
    }
    self->current = 0;
    return true;
}
