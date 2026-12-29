// @decomp-remove-flags /GT /fp:fast
// @decomp-flags /GA /fp:precise
// Server frame job dispatch with TLS job slot tracking.
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern "C" __declspec(selectany) unsigned long _tls_index = 0;

extern "C" {
#pragma comment(linker, "/include:g_AgW2hSrvTls0CPad")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_AgW2hSrvTls0CPad[0x0c] = {};
#pragma comment(linker, "/alternatename:g_tlsJobId_w2hs=g_AgW2hSrvTls0CVal")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) u32 g_AgW2hSrvTls0CVal = 0;
extern __declspec(thread) u32 g_tlsJobId_w2hs;

extern u8 g_csJob_1606958d8[];                                // 0x1606958d8
extern u32 g_mainTid_14171bc84;                               // 0x14171bc84
extern u32 g_mainJobId_14d40b954;                             // 0x14d40b954
extern double g_jobStart_1666ed4b0;                           // 0x1666ed4b0
extern double g_jobTotal_1666ed4f0;                           // 0x1666ed4f0
extern void (__fastcall* EnterCriticalSection_imp)(void* cs); // 0x1412969c0
extern void (__fastcall* LeaveCriticalSection_imp)(void* cs); // 0x1412969b0
extern u32 (__fastcall* GetCurrentThreadId_imp)();            // 0x141296978

double __fastcall sub_140466c00();                            // 0x140466c00
void __fastcall sub_14030a290(float dt, bool a, bool b);      // 0x14030a290
}

struct CAutoLock {
    void* m_cs;
    __forceinline CAutoLock(void* cs) : m_cs(cs) { EnterCriticalSection_imp(m_cs); }
    __forceinline ~CAutoLock() { LeaveCriticalSection_imp(m_cs); }
};

extern "C" {

// @decomp va=0x1402311e0 size=187 status=cleaned symbol=DispatchFrameServerJob
void __fastcall DispatchFrameServerJob(float dt, bool a, bool b) {
    CAutoLock lock(g_csJob_1606958d8);
    g_mainTid_14171bc84 = GetCurrentThreadId_imp();
    g_mainJobId_14d40b954 = g_tlsJobId_w2hs;
    g_jobStart_1666ed4b0 = sub_140466c00();
    sub_14030a290(dt, a, b);
    double elapsed = sub_140466c00() - g_jobStart_1666ed4b0;
    g_mainTid_14171bc84 = 0xffffffffu;
    g_mainJobId_14d40b954 = 0;
    g_jobTotal_1666ed4f0 += elapsed;
}

} // extern "C"
