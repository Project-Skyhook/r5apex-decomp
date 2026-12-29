// Server add soundscape file.
#include "tier0/platform.h"

namespace SoundscapeFiles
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
        int exact = reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetSymbol(&id, name, true);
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
};
struct Variable
{
    byte pad[0x48];
    Variable* parent;
    byte reserved[0x1c];
    int value;
};
extern Variable* debug_14D4ECBE8;
extern byte* fileSystem_14D4ECC48;
extern const char* Find_14119E548(const char*, const char*);
extern void Insert_1401B4CB0(void*, const char*, const int&);
extern void Destroy_140473210(Key*);

static FORCEINLINE const char* Name(Key* key)
{
    return reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetName((key->nameHigh << 8) | key->nameLow);
}
}
using namespace SoundscapeFiles;

// @decomp va=0x140e0a040 symbol=AddSoundscapeFile_140E0A040 status=cleaned name=AddSoundscapeFile subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddSoundscapeFile_140E0A040(Soundscapes* self, const char* file)
{
    Key* root = new Key(file);
    using Load = bool (*)(byte*, Key*, int, const char*, const char*);
    if ((*reinterpret_cast<Load**>(fileSystem_14D4ECC48))[65](fileSystem_14D4ECC48, root, 2, file, "GAME"))
    {
        for (Key* key = root; key; key = key->peer)
        {
            if (!key->child)
                continue;
            if (debug_14D4ECBE8->parent->value)
                Find_14119E548(Name(key), "{");
            const char* name = Name(key);
            int index = self->count;
            Insert_1401B4CB0(self->map, name, index);
            ++self->count;
        }
    }
    if (root)
    {
        Destroy_140473210(root);
        reinterpret_cast<System*>(g_KeyValues_141F105C0)->Free(root);
    }
}
