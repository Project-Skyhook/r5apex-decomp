// Engine core: initializes default Stryder / S3 / stats / accounts host ConVars from environment.
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{

struct ConVarParent
{
    void** vtable;
    u8 pad08[0x50];
    const char* pszString;
};

struct ConVarObj
{
    u8 pad00[0x18];
    s32 nFlags;
    u8 pad1C[0x0C];
    ConVarParent* pParent;

    FORCEINLINE const char* GetString() const
    {
        if (nFlags & 0x1000)
            return "FCVAR_NEVER_AS_STRING";
        return PointerOps::ThroughCarry(pParent->pszString ? pParent->pszString : "");
    }

    FORCEINLINE void SetValue(const char* val) const
    {
        reinterpret_cast<void(*)(ConVarParent*, const char*)>(pParent->vtable[14])(pParent, val);
    }

    FORCEINLINE void SetDefaultIfEmpty(const char* val) const
    {
        if (!*GetString())
            SetValue(val);
    }
};

static_assert(offsetof(ConVarObj, nFlags) == 0x18, "nFlags");
static_assert(offsetof(ConVarObj, pParent) == 0x28, "pParent");
static_assert(offsetof(ConVarParent, pszString) == 0x58, "pszString");

extern "C"
{
    extern u8 g_StryderHostsInit_14B37CA60;
    extern ConVarObj g_CvEnv_141870D20;
    extern ConVarObj g_CvHost0_141870820;
    extern ConVarObj g_CvHost1_141739CF0;
    extern ConVarObj g_CvHost2_141736850;
    extern ConVarObj g_CvHost3_1418705A0;
    extern ConVarObj g_CvHost4_14173F000;
    extern ConVarObj g_CvHost5_141740330;
    extern ConVarObj g_CvHost6_1417374C0;
    extern ConVarObj g_CvHost7_141738B20;
    extern ConVarObj g_CvHost8_14173A8D0;
    extern ConVarObj g_CvHost9_141870640;
    extern ConVarObj g_CvHost10_141870780;
    extern ConVarObj g_CvHost11_1418706E0;
    extern ConVarObj g_CvHost12_1417393B0;
    extern ConVarObj g_CvHost13_1418742F0;

    s32 Stricmp_140466D30(const char*, const char*);
    const char* FormatHost_140437C30(const char*, ...);
}

} // namespace

// @decomp va=0x140248820 symbol=InitStryderHosts_140248820 status=cleaned name=sub_140248820 subsys=engine_core
extern "C" void InitStryderHosts_140248820()
{
    if (g_StryderHostsInit_14B37CA60)
        return;

    g_StryderHostsInit_14B37CA60 = 1;
    const char* suffix = (Stricmp_140466D30(g_CvEnv_141870D20.GetString(), "RETAIL") == 0) ? "" : "-dev";

    const char* h0 = FormatHost_140437C30("R5-pc%s.stryder.respawn.com", suffix);
    const char* h1 = FormatHost_140437C30("R5-pc%s.stryder.respawn.com", suffix);
    const char* h2 = FormatHost_140437C30("R5-pc%s.s3.amazonaws.com", suffix);
    const char* h3 = FormatHost_140437C30("R5-pc-stats%s.stryder.respawn.com:8125", suffix);
    const char* h4 = FormatHost_140437C30("R5-pc-sub%s.stryder.respawn.com", suffix);

    g_CvHost0_141870820.SetDefaultIfEmpty(h0);
    g_CvHost1_141739CF0.SetDefaultIfEmpty(h1);
    g_CvHost2_141736850.SetDefaultIfEmpty(h0);
    g_CvHost3_1418705A0.SetDefaultIfEmpty(h0);

    if (!*g_CvHost4_14173F000.GetString())
        g_CvHost4_14173F000.SetValue(g_CvHost1_141739CF0.GetString());
    if (!*g_CvHost5_141740330.GetString())
        g_CvHost5_141740330.SetValue(g_CvHost1_141739CF0.GetString());
    if (!*g_CvHost6_1417374C0.GetString())
        g_CvHost6_1417374C0.SetValue(g_CvHost1_141739CF0.GetString());

    g_CvHost7_141738B20.SetDefaultIfEmpty(h2);
    g_CvHost8_14173A8D0.SetDefaultIfEmpty(h3);
    g_CvHost9_141870640.SetDefaultIfEmpty(h4);

    if (!*g_CvHost10_141870780.GetString())
        g_CvHost10_141870780.SetValue(g_CvHost9_141870640.GetString());
    if (!*g_CvHost11_1418706E0.GetString())
        g_CvHost11_1418706E0.SetValue(g_CvHost9_141870640.GetString());

    g_CvHost12_1417393B0.SetDefaultIfEmpty(h0);

    const char* acct = (Stricmp_140466D30(g_CvEnv_141870D20.GetString(), "RETAIL") == 0)
        ? "accounts.respawn.com"
        : FormatHost_140437C30("R5-steam%s.stryder.respawn.com", suffix);
    g_CvHost13_1418742F0.SetDefaultIfEmpty(acct);
}
