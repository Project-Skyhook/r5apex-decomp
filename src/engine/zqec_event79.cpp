#include <intrin.h>
#include "tier0/platform.h"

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

