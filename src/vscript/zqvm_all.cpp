// Origin SDK: synchronously queries all game info entries.
// @decomp-flags /EHsc /fp:precise
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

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
