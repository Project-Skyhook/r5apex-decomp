// Origin SDK: implements GetGameInfoSync, GetSettingSync.
// @decomp-flags /EHsc /fp:precise
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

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
        Text response;
        byte tail[0x168];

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

