// @decomp-flags /EHsc /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

// --- Merged from zqvm_all.cpp ---
namespace src_m0 {
// Origin SDK: synchronously queries all game info entries.

namespace OriginAll
{
    extern void* Allocate_1410E8660(size_t);
    extern "C" int g_Line_1417100C0;
    extern "C" const char* OriginErrorText_1410E8530(int);
    extern "C" int OriginReport_1410E8560(int, const char*, const char*, int, const char*);
    constexpr const char* source = R"(c:\depot\r5dev\thirdparty\origin-10.6.2.7\src\impl\originsdkimpl.cpp)";

    struct Text
    {
        union { const char* data; char local[16]; };
        size_t length, capacity;
        const char* c_str() const { return capacity < 16 ? local : data; }
    };
    struct SDK
    {
        byte pad[0x4c0];
        Text* service;
    };
    template<int Kind>
    struct Request
    {
        virtual void slot0();
        virtual void addRef();
        virtual void release();
        virtual void slot3();
        virtual void slot4();
        virtual void slot5();
        virtual void slot6();
        virtual void slot7();
        virtual int error();
        byte pad[8];
        byte body[0x70];
        byte available;
        Text name;
        byte flags[3];
        byte pad2;
        byte time0[16], time1[16], time2[16];
        byte active;
        Text strings[4];
        u32 status;
        byte tail[0x16c];

        bool execute(int);
    };
    template<int Kind>
    struct Ref
    {
        Request<Kind>* ptr;
        Ref(Request<Kind>* p) noexcept
        {
            *reinterpret_cast<Request<Kind>* volatile*>(&ptr) = p;
            ptr = p;
            if (ptr)
                ptr->addRef();
        }
        ~Ref()
        {
            u64 address;
            _addcarry_u64(0, reinterpret_cast<u64>(ptr), 0, &address);
            auto request = reinterpret_cast<Request<Kind>*>(address);
            if (request)
                request->release();
        }
    };

    extern Request<0>* Init_1410A5D90(void*, const char*, SDK*);

    struct GameInfo
    {
        const char* name;
        byte time1[16], time2[16];
        byte active, available;
        byte flags[3];
        byte pad;
        byte time0[16];
        const char* strings[4];
        u32 status;
    };
    struct Vector
    {
        Text* first;
        Text* last;
        Text* limit;
        Vector() : first(nullptr), last(nullptr), limit(nullptr) {}
        static void* operator new(size_t n) noexcept { return Allocate_1410E8660(n); }
    };
    extern u64 Register_1410AF430(SDK*, int, Vector*);
    extern void Append_1410A56B0(Vector*, const Text*);

    // @decomp va=0x1410abf90 symbol=OriginGetAllGameInfoSync status=cleaned name=OriginSDK::GetAllGameInfoSync subsys=squirrel_vm
    extern "C" int OriginGetAllGameInfoSync(SDK* sdk, GameInfo* output, u64* handle)
    {
        constexpr auto method = "Origin::OriginSDK::GetAllGameInfoSync";
        void* storage = Allocate_1410E8660(sizeof(Request<0>));
        void* volatile allocation = storage;
        Request<0>* result;
        if (storage)
        {
            memset(storage, 0, sizeof(Request<0>));
            result = Init_1410A5D90(storage, sdk->service->c_str(), sdk);
        }
        else
            result = nullptr;
        Ref<0> ref(result);
        auto req = ref.ptr;
        if (req->execute(15000))
        {
            auto list = new Vector;
            *handle = Register_1410AF430(sdk, 3, list);
            Append_1410A56B0(list, &req->name);
            Append_1410A56B0(list, &req->strings[0]);
            Append_1410A56B0(list, &req->strings[1]);
            Append_1410A56B0(list, &req->strings[2]);
            Append_1410A56B0(list, &req->strings[3]);
            memcpy(output->time1, req->time1, 16);
            output->flags[0] = req->flags[0];
            output->name = list->first[0].c_str();
            output->flags[1] = req->flags[1];
            output->flags[2] = req->flags[2];
            memcpy(output->time0, req->time0, 16);
            output->active = req->active;
            memcpy(output->time2, req->time2, 16);
            output->available = req->available;
            output->strings[0] = list->first[1].c_str();
            output->strings[1] = list->first[2].c_str();
            output->strings[2] = list->first[3].c_str();
            output->strings[3] = list->first[4].c_str();
            output->status = req->status;
            return OriginReport_1410E8560(0, OriginErrorText_1410E8530(0), source, g_Line_1417100C0 + 34, method);
        }
        return OriginReport_1410E8560(req->error(), OriginErrorText_1410E8530(req->error()), source, g_Line_1417100C0 + 37, method);
    }
}
} // namespace src_m0

// --- Merged from zqvm_deque.cpp ---
namespace src_m1 {
extern void OriginFree_1410E8670(void*);

struct OriginString
{
    union { char* text; char local[16]; };
    size_t length;
    size_t capacity;
};

struct OriginStringDeque
{
    void* proxy;
    OriginString** blocks;
    size_t capacity;
    size_t first;
    size_t count;
};

// @decomp va=0x1410a7680 symbol=DestroyOriginStringDeque_1410A7680 status=cleaned name=sub_1410a7680 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyOriginStringDeque_1410A7680(OriginStringDeque* self) noexcept
{
    while (size_t count = static_cast<volatile OriginStringDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile OriginStringDeque*>(self)->capacity - 1;
        const size_t slot = last & mask;
        u64 address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(static_cast<volatile OriginStringDeque*>(self)->blocks)));
        u64 ptr;
        _addcarry_u64(0, reinterpret_cast<u64>(reinterpret_cast<OriginString**>(address)[slot]), 0, &ptr);
        OriginString* entry = reinterpret_cast<OriginString*>(ptr);
        [=]() noexcept {
            if (entry->capacity >= sizeof(entry->local))
                OriginFree_1410E8670(entry->text);
            entry->length = 0;
            entry->capacity = sizeof(entry->local) - 1;
            entry->local[0] = 0;
        }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [=]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [=]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [=]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}
} // namespace src_m1

// --- Merged from zqvm_query.cpp ---
namespace src_m2 {
// Origin SDK: implements GetGameInfoSync, GetSettingSync.

namespace OriginQuery
{
    extern void* Allocate_1410E8660(size_t);
    extern "C" int g_Line_1417100B8;
    extern "C" const char* OriginErrorText_1410E8530(int);
    extern "C" int OriginReport_1410E8560(int, const char*, const char*, int, const char*);
    constexpr const char* source = R"(c:\depot\r5dev\thirdparty\origin-10.6.2.7\src\impl\originsdkimpl.cpp)";

    struct Text
    {
        union { const char* data; char local[16]; };
        size_t length, capacity;
        const char* c_str() const { return capacity < 16 ? local : data; }
    };
    struct SDK
    {
        byte pad[0x4c0];
        Text* service;
    };
    template<int Kind> struct ResponseType { using Type = Text; };
    template<> struct ResponseType<2> { using Type = byte; };

    template<int Kind>
    struct Request
    {
        virtual void slot0();
        virtual void addRef();
        virtual void release();
        virtual void slot3();
        virtual void slot4();
        virtual void slot5();
        virtual void slot6();
        virtual void slot7();
        virtual int error();
        byte pad[8];
        byte body[0x70];
        typename ResponseType<Kind>::Type response;
        byte tail[Kind == 2 ? 0x16f : 0x168];

        bool execute(int);
    };
    template<int Kind>
    struct Ref
    {
        Request<Kind>* ptr;
        Ref(Request<Kind>* p) noexcept
        {
            *reinterpret_cast<Request<Kind>* volatile*>(&ptr) = p;
            ptr = p;
            if (ptr)
                ptr->addRef();
        }
        ~Ref() { if (ptr) ptr->release(); }
    };

    extern "C" int g_Line_141710090;
    struct Instance;
    extern "C" Instance* g_Current_14289F880;
    extern "C" int g_Count_14289F888;
    extern "C" Instance* g_Instances_14289F890[];
    extern "C" int Shutdown_1410AFFA0(Instance*);
    extern void Destroy_1410A7D40(Instance*);
    extern void OriginFree_1410E8670(void*);
    extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

    struct Instance
    {
        volatile long refs;
        ~Instance() noexcept(false) { Destroy_1410A7D40(this); }
        static void operator delete(void* p) noexcept { OriginFree_1410E8670(p); }
    };

    // @decomp va=0x1410af590 symbol=OriginRelease status=cleaned name=OriginSDK::Release subsys=squirrel_vm
    extern "C" int OriginRelease(Instance* sdk)
    {
        constexpr auto method = "Origin::OriginSDK::Release";
        if (_InterlockedExchangeAdd(&sdk->refs, -1) == 1)
        {
            for (int i = 0; i < g_Count_14289F888; ++i)
            {
                if (g_Instances_14289F890[i] == sdk)
                {
                    g_Instances_14289F890[i] = nullptr;
                    int remaining = g_Count_14289F888 - i - 1;
                    if (remaining > 0)
                        MoveBytes_14119E100(g_Instances_14289F890 + i, g_Instances_14289F890 + i + 1, remaining * sizeof(Instance*));
                    --g_Count_14289F888;
                    break;
                }
            }
            g_Current_14289F880 = sdk == g_Current_14289F880 ? nullptr : g_Current_14289F880;
            int code = Shutdown_1410AFFA0(sdk);
            delete sdk;
            return OriginReport_1410E8560(code, OriginErrorText_1410E8530(code), source, g_Line_141710090 + 14, method);
        }
        return OriginReport_1410E8560(0x42010002, OriginErrorText_1410E8530(0x42010002), source, g_Line_141710090 + 17, method);
    }

    extern "C" int g_Line_1417100C4;
    extern "C" bool IsConnected_1410E8C80(void*);
    extern "C" Request<2>* Init_1410A66D0(void*, const char*, SDK*);
    extern "C" bool Execute_1410AB1B0(Request<2>*, int);
    static_assert(sizeof(Request<2>) == 0x1f0, "CheckOnline request size");

    // @decomp va=0x1410a8f80 symbol=OriginCheckOnline status=cleaned name=OriginSDK::CheckOnline subsys=squirrel_vm
    extern "C" int OriginCheckOnline(SDK* sdk, byte* online)
    {
        constexpr auto method = "Origin::OriginSDK::CheckOnline";
        if (!online)
            return OriginReport_1410E8560(0xa2000004, OriginErrorText_1410E8530(0xa2000004), source, g_Line_1417100C4 + 2, method);
        if (IsConnected_1410E8C80(sdk->pad + 0x1b0))
        {
            int code = 0;
            void* storage = Allocate_1410E8660(sizeof(Request<2>));
            void* volatile allocation = storage;
            Request<2>* result;
            if (storage)
            {
                memset(storage, 0, sizeof(Request<2>));
                result = Init_1410A66D0(storage, sdk->service[9].c_str(), sdk);
            }
            else
                result = nullptr;

            Ref<2> ref(result);
            if (Execute_1410AB1B0(result, 15000))
                *online = result->response;
            else
                code = result->error();
            return OriginReport_1410E8560(code, OriginErrorText_1410E8530(code), source, g_Line_1417100C4 + 21, method);
        }
        return OriginReport_1410E8560(0xa0020000, OriginErrorText_1410E8530(0xa0020000), source, g_Line_1417100C4 + 25, method);
    }

    extern Request<0>* Init_1410A6500(void*, const char*, SDK*);
    extern int SetInfo_1410AC480(SDK*, void*, int);

    // @decomp va=0x1410ac540 symbol=OriginGetGameInfoSync status=cleaned name=OriginSDK::GetGameInfoSync subsys=squirrel_vm
    extern "C" int OriginGetGameInfoSync(SDK* sdk, int key, char* buffer, size_t* size)
    {
        constexpr auto method = "Origin::OriginSDK::GetGameInfoSync";
        if (!buffer || !*size)
            return OriginReport_1410E8560(0xa2000004, OriginErrorText_1410E8530(0xa2000004), source, g_Line_1417100B8 + 2, method);

        void* storage = Allocate_1410E8660(sizeof(Request<0>));
        void* volatile allocation = storage;
        Request<0>* result;
        if (storage)
        {
            memset(storage, 0, sizeof(Request<0>));
            result = Init_1410A6500(storage, sdk->service->c_str(), sdk);
        }
        else
            result = nullptr;
        Ref<0> ref(result);
        auto req = ref.ptr;
        int code = SetInfo_1410AC480(sdk, req->body, key);
        if (code)
            return OriginReport_1410E8560(code, OriginErrorText_1410E8530(code), source, g_Line_1417100B8 + 8, method);

        if (req->execute(15000))
        {
            u64 address;
            _addcarry_u64(0, reinterpret_cast<u64>(&req->response), 0, &address);
            auto response = reinterpret_cast<Text*>(address);
            auto length = response->length;
            if (length >= *size)
            {
                *size = length + 1;
                return OriginReport_1410E8560(0xa2000006, OriginErrorText_1410E8530(0xa2000006), source, g_Line_1417100B8 + 17, method);
            }
            strncpy(buffer, response->c_str(), *size);
            *size = length;
            return OriginReport_1410E8560(0, OriginErrorText_1410E8530(0), source, g_Line_1417100B8 + 23, method);
        }
        return OriginReport_1410E8560(req->error(), OriginErrorText_1410E8530(req->error()), source, g_Line_1417100B8 + 26, method);
    }

    extern "C" int g_Line_1417100A8;
    extern Request<1>* Init_1410A6A70(void*, const char*, SDK*);
    extern int SetSetting_1410ACAE0(SDK*, void*, int);

    // @decomp va=0x1410acba0 symbol=OriginGetSettingSync status=cleaned name=OriginSDK::GetSettingSync subsys=squirrel_vm
    extern "C" int OriginGetSettingSync(SDK* sdk, int key, char* buffer, size_t* size)
    {
        constexpr auto method = "Origin::OriginSDK::GetSettingSync";
        if (!buffer || !*size)
            return OriginReport_1410E8560(0xa2000004, OriginErrorText_1410E8530(0xa2000004), source, g_Line_1417100A8 + 2, method);

        void* storage = Allocate_1410E8660(sizeof(Request<1>));
        void* volatile allocation = storage;
        Request<1>* result;
        if (storage)
        {
            memset(storage, 0, sizeof(Request<1>));
            result = Init_1410A6A70(storage, sdk->service->c_str(), sdk);
        }
        else
            result = nullptr;
        Ref<1> ref(result);
        auto req = ref.ptr;
        int code = SetSetting_1410ACAE0(sdk, req->body, key);
        if (code)
            return OriginReport_1410E8560(code, OriginErrorText_1410E8530(code), source, g_Line_1417100A8 + 8, method);

        if (req->execute(15000))
        {
            u64 address;
            _addcarry_u64(0, reinterpret_cast<u64>(&req->response), 0, &address);
            auto response = reinterpret_cast<Text*>(address);
            auto length = response->length;
            if (length >= *size)
            {
                *size = length + 1;
                return OriginReport_1410E8560(0xa2000006, OriginErrorText_1410E8530(0xa2000006), source, g_Line_1417100A8 + 18, method);
            }
            strncpy(buffer, response->c_str(), *size);
            *size = length;
            return OriginReport_1410E8560(0, OriginErrorText_1410E8530(0), source, g_Line_1417100A8 + 24, method);
        }
        return OriginReport_1410E8560(req->error(), OriginErrorText_1410E8530(req->error()), source, g_Line_1417100A8 + 27, method);
    }
}
} // namespace src_m2

// --- Merged from zqvm_shutdown.cpp ---
namespace src_m3 {
// Origin SDK: shuts down the OriginSDK session and cleans up resources.

namespace OriginShutdown
{
    struct Entry { Entry* left; byte pad[24]; size_t key; };
    struct SDK
    {
        u64 state;
        Entry* head;
        size_t count;
        byte rest[0x28];
        byte mutex[0x50];
        byte gap[0x50];
        byte channel[0xd0];
        byte transport[0x68];
        byte transportMutex[0x50];
        byte padding[0xd8];
        byte queue[0x28];
    };
    extern int Lock_141159080(void*);
    extern int Unlock_1411590E0(void*);
    extern void Throw_141158BA8(int);
    extern int Notify_1410D99E0(SDK*, bool);
    extern bool Connected_1410E8BB0(void*);
    extern void Disconnect_1410B0140(SDK*);
    extern void ClearChannel_1410F9860(void*);
    extern void ClearQueue_1410B1C00(void*);
    extern void ClearCallbacks_1410D01F0(SDK*);
    extern void Release_1410A9340(SDK*, size_t);
    extern "C" int g_ShutdownLine_1417100D0;
    extern "C" const char* OriginErrorText_1410E8530(int);
    extern "C" int OriginReport_1410E8560(int, const char*, const char*, int, const char*);

    struct Guard
    {
        void* mutex;
        Guard(void* m, bool save = false)
        {
            if (save)
                *reinterpret_cast<void* volatile*>(&mutex) = m;
            mutex = m;
            if (int e = Lock_141159080(m))
                [=]() noexcept { Throw_141158BA8(e); }();
        }
        ~Guard() { if (int e = Unlock_1411590E0(mutex)) Throw_141158BA8(e); }
    };

    FORCEINLINE int Report(int code, int line)
    {
        return OriginReport_1410E8560(code, OriginErrorText_1410E8530(code),
            R"(c:\depot\r5dev\thirdparty\origin-10.6.2.7\src\impl\originsdkimpl.cpp)",
            line, "Origin::OriginSDK::Shutdown");
    }

    // @decomp va=0x1410affa0 symbol=OriginShutdownSDK status=cleaned name=Origin::OriginSDK::Shutdown subsys=squirrel_vm
    extern "C" int OriginShutdownSDK(SDK* sdk)
    {
        if (Notify_1410D99E0(sdk, true))
        {
            Report(0x400a0010, g_ShutdownLine_1417100D0 + 5);
            Notify_1410D99E0(sdk, false);
        }
        if (Connected_1410E8BB0(sdk->transport))
        {
            bool leaked = false;
            Disconnect_1410B0140(sdk);
            ClearChannel_1410F9860(sdk->channel);
            {
                Guard lock(sdk->transportMutex);
                ClearQueue_1410B1C00(sdk->queue);
            }
            ClearCallbacks_1410D01F0(sdk);
            {
                Guard lock(sdk->mutex, true);
                while (sdk->count > 0)
                {
                    leaked = true;
                    u64 rawHead;
                    _addcarry_u64(0, reinterpret_cast<u64>(sdk->head), 0, &rawHead);
                    auto head = reinterpret_cast<Entry*>(rawHead);
                    auto left = head->left;
                    Release_1410A9340(sdk, left->key);
                }
            }
            if (leaked)
                return Report(0xa3010003, g_ShutdownLine_1417100D0 + 37);
            return Report(0, g_ShutdownLine_1417100D0 + 39);
        }
        return Report(0xa0010000, g_ShutdownLine_1417100D0 + 42);
    }
}
} // namespace src_m3
