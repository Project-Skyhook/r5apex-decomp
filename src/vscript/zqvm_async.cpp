// Origin SDK: dispatches an asynchronous enumeration read request.
#include "tier0/platform.h"

namespace
{
struct Handle
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual bool available() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual int error() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual bool ready() = 0;
    virtual int read(void*, size_t, size_t, size_t, size_t*) = 0;
};
extern "C" bool OriginValidate_1410AEE50(void*, Handle*);
extern "C" int g_EnumerationLine_1417100DC;
extern "C" int g_EnumerationLine_1417100E0;
constexpr const char* asyncMethod = "Origin::OriginSDK::ReadEnumeration";
extern "C" const char* OriginErrorText_1410E8530(int);
extern "C" int OriginReport_1410E8560(int, const char*, const char*, int, const char*);
constexpr const char* source = R"(c:\depot\r5dev\thirdparty\origin-10.6.2.7\src\impl\originenumeration.cpp)";
constexpr const char* method = "Origin::OriginSDK::ReadEnumerationSync";
}

static FORCEINLINE int ReadSync(void* sdk, Handle* h, void* buffer, size_t size, size_t start, size_t count, size_t* result)
{
    if (!OriginValidate_1410AEE50(sdk, h))
        return OriginReport_1410E8560(0xa1000000, OriginErrorText_1410E8530(0xa1000000), source, g_EnumerationLine_1417100DC + 2, method);

    if (h->ready())
    {
        return OriginReport_1410E8560(h->read(buffer, size, start, count, result),
            OriginErrorText_1410E8530(h->read(buffer, size, start, count, result)),
            source, g_EnumerationLine_1417100DC + 10, method);
    }

    return OriginReport_1410E8560(h->error(), OriginErrorText_1410E8530(h->error()), source, g_EnumerationLine_1417100DC + 14, method);
}


// @decomp va=0x1410b2470 symbol=OriginReadEnumeration status=cleaned name=OriginReadEnumeration subsys=squirrel_vm
extern "C" int OriginReadEnumeration(void* sdk, Handle* h, void* buffer, size_t size, size_t start, size_t count, size_t* result)
{
    if (!OriginValidate_1410AEE50(sdk, h))
        return OriginReport_1410E8560(0xa1000000, OriginErrorText_1410E8530(0xa1000000), source, g_EnumerationLine_1417100E0 + 2, asyncMethod);

    if (h->available())
        return ReadSync(sdk, h, buffer, size, start, count, result);

    return OriginReport_1410E8560(1, OriginErrorText_1410E8530(1), source, g_EnumerationLine_1417100E0 + 12, asyncMethod);
}
