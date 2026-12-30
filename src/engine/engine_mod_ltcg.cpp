// @decomp-flags /Oi-
// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Buffer
{
    ~Buffer();
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

FORCEINLINE Buffer::~Buffer()
{
    if (grow >= 0)
    {
        if (data)
        {
            Memory()->Free(data);
            data = nullptr;
        }
        capacity = 0;
    }
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* reserved;
        const char* (*GetName)(KeySystem*, int);
        void* slots[5];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName : 24;
    u32 nameLow : 8;
    u32 reserved;
    const char* narrowValue;
    const wchar_t* wideValue;
    union
    {
        void* data;
        int integer;
        float real;
    };
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE static void operator delete(void* storage)
    {
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, storage);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName = 0;
        nameLow = 0;
        type = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = foldedSymbol;
        nameLow = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }

};
extern "C"
{
    bool KeyValues_LoadText(void*, const char*, const char*, void*, const char*, void*, int);
    void Release_140473210(KeyValues*);
    void* Open_1411B2A54(const char*, const char*);
    int Seek_1411BD364(void*, long, int);
    long Tell_1411BD0E0(void*);
    size_t Read_1411BD5EC(void*, size_t, size_t, void*);
    int Close_1411B2AE4(void*);
}
struct Bytes
{
    char* data;
    s64 capacity, grow;
    int count;

    FORCEINLINE void Clear()
    {
        if (grow >= 0)
        {
            if (data)
            {
                Memory()->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
    FORCEINLINE ~Bytes()
    {
        count = 0;
        Clear();
        // The underlying storage destructor checks ownership again after purge.
        if (grow >= 0 && _mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)data)))
            Memory()->Free(data);
    }
};
extern "C" __declspec(noalias) void Grow_1401E1080(Bytes*, int);
}

// KeyValues_LoadText discards the path and evaluator. Preserve its LTCG calling convention.
static DECOMP_NOINLINE bool Load_1404763C0(void* root, const char* name, const char* text, void* fs, const char*, void*, int flags)
{
    return KeyValues_LoadText(root, name, text, fs, nullptr, nullptr, flags);
}

extern "C" __declspec(dllexport) bool ReadKeysLoadFileText(void* root, const char* name, const char* text, void* fs, int flags)
{
    return Load_1404763C0(root, name, text, fs, nullptr, nullptr, flags);
}

// @decomp va=0x140448830 symbol=ReadKeyValuesFile_140448830 status=cleaned name=KeyValues__ReadKeyValuesFile subsys=engine_core
extern "C" DECOMP_NOINLINE KeyValues* ReadKeyValuesFile_140448830(FileSystem* fs, const char* name)
{
    Bytes chars;
    chars.grow = 0;
    chars.data = nullptr;
    chars.capacity = 0;
    chars.count = 0;
    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    const char* text;
    if (fs)
    {
        ++fs;
        if (!fs->table->Read(fs, name, "NONE", &buffer, 0, 0, nullptr))
            return nullptr;
        text = reinterpret_cast<const char*>(buffer.data);
    }
    else
    {
        void* file = Open_1411B2A54(name, "rb");
        if (!file)
            return nullptr;
        Seek_1411BD364(file, 0, 2);
        int length32 = Tell_1411BD0E0(file);
        chars.count = 0;
        _ReadWriteBarrier();
        int size = length32 + 1;
        if (size)
        {
            Grow_1401E1080(&chars, size);
            ptrdiff_t move = chars.count - size;
            if (move > 0 && size > 0)
                memmove(chars.data + size, chars.data, move);
        }
        Seek_1411BD364(file, 0, 0);
        ptrdiff_t length = chars.count - 1;
        Read_1411BD5EC(chars.data, 1, length, file);
        Close_1411B2AE4(file);
        chars.data[length] = 0;
        text = chars.data;
    }
    KeyValues* root = new KeyValues("");
    if (!Load_1404763C0(root, name, text, nullptr, nullptr, nullptr, 3))
    {
        if (root)
        {
            Release_140473210(root);
            KeyValues::operator delete(root);
        }
        return nullptr;
    }
    return root;
}

namespace
{
struct DataCenterResponse
{
    byte reserved[8];
    int status;
    byte pad[20];
    const char* text;
};
struct DataCenterRequest { void* context; DataCenterResponse* response; };
extern "C" int g_DataCenterStatus_1666ED244;
extern "C" bool ParseDataCenters_1402470E0(KeyValues* root);
}

// @decomp va=0x1402473c0 symbol=DataCenters_OnResponse status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool DataCenters_OnResponse(DataCenterRequest* request)
{
    int status = request->response->status;
    g_DataCenterStatus_1666ED244 = status;
    if (status != 200)
        return false;
    const char* name = "datacenter list results";
    auto* root = new KeyValues(name);
    if (Load_1404763C0(root, name, request->response->text, nullptr, nullptr, nullptr, 3))
    {
        bool result = ParseDataCenters_1402470E0(root);
        if (root)
        {
            Release_140473210(root);
            KeyValues::operator delete(root);
        }
        return result;
    }
    if (root)
    {
        Release_140473210(root);
        KeyValues::operator delete(root);
    }
    g_DataCenterStatus_1666ED244 = -1;
    return false;
}

namespace
{
struct SearchSlot
{
    byte active, closing;
    byte reserved[0xecb4 - 2];
    int state;
    byte reserved2[0xed10 - 0xecb8];
    u32 handle;
    byte padding[0xf840 - 0xed14];
};
struct RequestSerial { u32 value; byte reserved[0x574]; };
extern "C" SearchSlot g_SearchSlots_162C612E8[];
extern "C" RequestSerial g_RequestSerials_14C064494[];
extern "C" DataCenterRequest g_Requests_14C113490[];
extern "C" void FinishSearch_1402476A0(SearchSlot*);
extern "C" void ParseSearch_140247EC0(SearchSlot*, KeyValues*);
extern "C" void DeleteKeys_140475A30(KeyValues*);

static FORCEINLINE DataCenterRequest* ResolveRequest(u32 handle)
{
    u32 index = handle & 0xffff;
    if (index > 512)
        return nullptr;
    if (g_RequestSerials_14C064494[index].value != handle)
        return nullptr;
    return &g_Requests_14C113490[index];
}
}

// @decomp va=0x140248170 symbol=ServerSearch_OnResponse status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool ServerSearch_OnResponse(DataCenterRequest* request, u32 index)
{
    auto* slot = &g_SearchSlots_162C612E8[index];
    auto* resolved = ResolveRequest(slot->handle);
    if (resolved != request || !slot->active || slot->closing)
        return true;
    if (request->response->status != 200)
    {
        slot->state = 2;
        FinishSearch_1402476A0(slot);
        return true;
    }
    const char* name = "empty server search results";
    auto* root = new KeyValues(name);
    if (Load_1404763C0(root, name, request->response->text, nullptr, nullptr, nullptr, 3))
    {
        ParseSearch_140247EC0(slot, root);
        DeleteKeys_140475A30(root);
    }
    else
    {
        DeleteKeys_140475A30(root);
        slot->state = 3;
        FinishSearch_1402476A0(slot);
    }
    return true;
}

namespace
{
struct Model
{
    byte pad[0x110];
    int type;
    byte reserved[0x24];
    KeyValues* keys;
    u16 handle;
};
struct StudioHeader
{
    byte reserved[0x140];
    int offset, length;
};
struct ModelCache
{
    struct Methods
    {
        void* slots[13];
        StudioHeader* (*Get)(ModelCache*, u16, bool);
    }* methods;
};
struct ModelInfo
{
    struct Methods
    {
        void* slots[4];
        const char* (*GetName)(ModelInfo*, Model*);
    }* methods;
};
struct CriticalSection;
extern "C" CriticalSection g_ModelLock_160695928;
extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection*);
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" ModelInfo g_ModelInfo_14173B210;
}

// @decomp va=0x1402588d0 symbol=Model_GetKeyValues status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE KeyValues* Model_GetKeyValues(void*, Model* model)
{
    EnterCriticalSection(&g_ModelLock_160695928);
    if (!model->keys)
    {
        const char* text;
        if (model->type == 3)
        {
            auto* cache = g_ModelCache_14D40B328;
            auto* header = cache->methods->Get(cache, model->handle, false);
            if (header)
                text = header->length ? reinterpret_cast<const char*>(header) + header->offset : nullptr;
            else
                text = nullptr;
        }
        else
            text = nullptr;
        auto* root = new KeyValues("");
        auto* info = &g_ModelInfo_14173B210;
        const char* name = info->methods->GetName(info, model);
        if (Load_1404763C0(root, name, text, nullptr, nullptr, nullptr, 3))
            model->keys = root;
        else if (root)
        {
            Release_140473210(root);
            KeyValues::operator delete(root);
        }
    }
    auto* keys = model->keys;
    LeaveCriticalSection(&g_ModelLock_160695928);
    return keys;
}
