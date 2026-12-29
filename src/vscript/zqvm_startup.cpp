// Origin SDK: initializes and tears down the Origin SDK runtime.
// @decomp-flags /GS /fp:precise
#include "tier0/platform.h"
#include <stdlib.h>

namespace OriginStub
{
    struct Options { const char* id; byte rest[32]; };
    struct Text
    {
        union { char local[16]; const char* data; };
        size_t length, capacity;
        const char* c_str() const { return capacity >= 16 ? data : local; }
    };
    struct SDK { byte prefix[0x470]; Text version; };
    struct Output
    {
        const char *version, *content, *connection;
        SDK* instance;
    };
    extern void Log_1410E8500(int, const char*);
    extern bool Active_1410AB710();
    extern SDK* Get_1410ABF80();
    extern int AddRef_1410A89B0(SDK*);
    extern int Release_1410AF590(SDK*);
    extern int Start_1410A9100(u32, u16, Options*, Output*);
    extern int Line_14171001C;
    extern int Line_141710000;
    extern "C" const char* OriginErrorText_1410E8530(int);
    extern "C" int OriginReport_1410E8560(int, const char*, const char*, int, const char*);
    constexpr const char* source = R"(c:\depot\r5dev\thirdparty\origin-10.6.2.7\src\impl\originsdkstub.cpp)";

    FORCEINLINE void Shutdown()
    {
        Log_1410E8500(0x3000000, "OriginShutdown entered");
        if (Active_1410AB710())
            Release_1410AF590(Get_1410ABF80());
        else
            OriginReport_1410E8560(0xa0010000, OriginErrorText_1410E8530(0xa0010000), source, Line_14171001C + 7, "OriginShutdown");
    }

    // @decomp va=0x1410a4020 symbol=OriginStartup status=cleaned name=OriginStartup subsys=squirrel_vm
    extern "C" int OriginStartup(u32 flags, u16 port, const Options* input, Output* output)
    {
        Log_1410E8500(0x3000000, "OriginStartup entered");
        int code;
        if (Active_1410AB710() && !(flags & 0x400))
        {
            code = AddRef_1410A89B0(Get_1410ABF80());
            if (output)
            {
                output->version = Get_1410ABF80()->version.c_str();
                output->instance = Get_1410ABF80();
            }
        }
        else
        {
            Options options = *input;
            const char* content = getenv("ContentId");
            const char* connection = getenv("EAConnectionId");
            const char* lsx = getenv("EALsxPort");
            if ((content || connection) && !(flags & 0x800))
                options.id = connection ? connection : content;
            if (!port && lsx)
                port = static_cast<u16>(atoi(lsx));
            code = Start_1410A9100(flags, port, &options, output);
            if (code < 0)
                Shutdown();
            if (output)
            {
                if (flags & 0x800)
                {
                    output->content = options.id;
                    output->connection = "";
                }
                else
                {
                    output->content = content ? content : options.id;
                    output->connection = connection ? connection : "";
                }
            }
        }
        return OriginReport_1410E8560(code, OriginErrorText_1410E8530(code), source, Line_141710000 + 65, "OriginStartup");
    }
}
