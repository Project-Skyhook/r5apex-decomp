// @decomp-remove-flags /GT /fp:fast
// @decomp-flags /GA /fp:precise
// Network HTTP request polling helper with TLS affinity check.
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

extern "C" __declspec(selectany) unsigned long _tls_index = 0;

struct HttpReq {
    s32 m_state;    // 0x00
    u32 m_pad04;    // 0x04
    s32 m_affinity; // 0x08
};

struct HttpSlot {
    HttpReq* m_req; // 0x00
    u64 m_pad08;    // 0x08
};
static_assert(sizeof(HttpSlot) == 0x10, "HttpSlot size");

extern "C" {
#pragma comment(linker, "/include:g_AgW2gNetTls0CPad")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_AgW2gNetTls0CPad[0x0c] = {};
#pragma comment(linker, "/alternatename:g_tlsJobId_w2gn=g_AgW2gNetTls0CVal")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) u32 g_AgW2gNetTls0CVal = 0;
extern __declspec(thread) u32 g_tlsJobId_w2gn;

extern u32 (__fastcall* GetCurrentThreadId_imp)(); // 0x141296978
extern u32 g_mainTid_14171bc84;                     // 0x14171bc84
extern u32 g_mainJobId_14d40b954;                   // 0x14d40b954
extern HttpSlot g_httpSlots_14c113490[0x200];       // 0x14c113490

void __cdecl sub_14032a050(HttpSlot* slot);         // 0x14032a050
}

static __forceinline u32 GetTlsJobId() {
    return g_tlsJobId_w2gn;
}

extern "C" {

// @decomp va=0x14032a6f0 size=127 status=cleaned symbol=Http_PollRequests
void __fastcall Http_PollRequests() {
    s32 aff = (GetCurrentThreadId_imp() == g_mainTid_14171bc84 &&
               g_mainJobId_14d40b954 == GetTlsJobId());
    HttpSlot* slot = g_httpSlots_14c113490;
    for (int i = 0; i < 0x200; ++i, ++slot) {
        HttpReq* req = slot->m_req;
        if (req->m_affinity == aff && req->m_state != 0)
            sub_14032a050(slot);
    }
}

} // extern "C"
