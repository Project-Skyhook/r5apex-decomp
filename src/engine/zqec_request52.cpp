// @decomp-ltcg
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct Buffer
{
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

struct Search
{
    bool active, cancelled;
    float started, lastPing;
    bool ping;
    u64 token;
    bool retry;
    int attempts, type;
    byte pad[4];
    char name[32];
    byte pad2[24];
    int count;
    byte pad3[0xecb0 - 0x64];
    bool submit;
    int status;
    Buffer form;
    u32 handle;
    char url[2048];
    byte buffer[0x320];
    int total;
    bool connecting;
};
static_assert(sizeof(Search) == 0xf840, "Search stride");
struct ConVar { byte pad[88]; const char* text; };
struct Center { char name[100]; int ping; byte pad[76]; };
extern "C" {
extern int g_RegionFlags_14173D188, g_UrlFlags_14173D358, g_TokenFlags_1418708D8, g_UidFlags_141840588;
extern ConVar *g_Region_14173D198, *g_Url_14173D368, *g_Token_1418708E8, *g_Uid_141840598;
extern int g_Count_16068CCC0;
extern Center g_Centers_16068CD04[];
char* CopyText_1411BD6D0(char*, const char*, size_t);
void Format_14047CBE0(char*, int, const char*, ...);
double Time_140466C00();
void Reset_14047F070(Buffer*, int);
void Header_1402479E0(Buffer*);
bool WriteFormField_140328590(Buffer*, const char*, const char*);
void Print_14047EEA0(Buffer*, const char*, ...);
static DECOMP_NOINLINE u64 V_atoui64_14047C4B0(const char* text)
{
    u64 value = 0;
    if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
    {
        text += 2;
        for (;;)
        {
            u64 c = *text++;
            if (c >= '0' && c <= '9')
                value = (value << 4) + c - '0';
            else if (c >= 'a' && c <= 'f')
                value = (value << 4) + c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                value = (value << 4) + c - 'A' + 10;
            else
                return value;
        }
    }
    if (text[0] == 39)
        return text[1];
    for (;;)
    {
        u64 c = *text++;
        if (c < '0' || c > '9')
            return value;
        value = value * 10 + c - '0';
    }
}}
static FORCEINLINE const char* Text(ConVar* var, int flags)
{
    if (flags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    return var->text ? var->text : "";
}
}

// @decomp va=0x140248320 symbol=SearchRequest_140248320 status=matched name=sub_140248320 subsys=engine_core
extern "C" DECOMP_NOINLINE void SearchRequest_140248320(Search* search)
{
    char region[64];
    CopyText_1411BD6D0(region, Text(g_Region_14173D198, g_RegionFlags_14173D188), 64);
    region[63] = 0;
    for (char* p = region; *p; ++p)
        if (*p == ' ')
            *p = '+';
    char query[256] = {};
    Format_14047CBE0(query, 256, "emptyservers-client");
    float elapsed = float(Time_140466C00() - search->started);
    Format_14047CBE0(search->url, 2048, "%s%s?qt=%s&dc=%s&it=%i&searchT=%0.1f",
        Text(g_Url_14173D368, g_UrlFlags_14173D358), "emptyservers/", query, region, search->attempts, elapsed);
    Buffer* form = &search->form;
    form->flags |= 5;
    form->get = 0;
    form->put = 0;
    form->error = 0;
    form->offset = 0;
    form->maxPut = -1;
    Reset_14047F070(form, 0);
    Header_1402479E0(form);
    const char* token = Text(g_Token_1418708E8, g_TokenFlags_1418708D8);
    u64 uid = V_atoui64_14047C4B0(Text(g_Uid_141840598, g_UidFlags_141840588));
    WriteFormField_140328590(form, "securityToken", token);
    Print_14047EEA0(form, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(form, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "securityUID");
    Print_14047EEA0(form, "%llu\r\n", uid);
    if (g_Count_16068CCC0 > 0)
    {
        Center* center = g_Centers_16068CD04;
        int i = 0;
        do
        {
            i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(i));
            char key[16], value[64];
            Format_14047CBE0(key, 16, "dcp%i", i);
            Format_14047CBE0(value, 64, "%s::%d", center->name, center->ping);
            WriteFormField_140328590(form, key, value);
            ++i;
            ++center;
        } while (i < g_Count_16068CCC0);
    }
    Print_14047EEA0(form, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");
    search->submit = true;
    search->retry = false;
}
