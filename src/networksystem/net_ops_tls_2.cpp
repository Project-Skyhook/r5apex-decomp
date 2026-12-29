// @decomp-ltcg
// Network worker TLS busy flag wrapper.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

extern "C" __declspec(selectany) unsigned long _tls_index = 0;

struct NetStateTable_w2fn {
    u8 pad00[0x18648];
    u8 m_busyFlags[64];
};

extern "C" {
#pragma comment(linker, "/include:g_AgW2fNetTls08Pad")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_AgW2fNetTls08Pad[0x08] = {};
#pragma comment(linker, "/alternatename:g_tlsWorkerId_w2fn=g_AgW2fNetTls08Val")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) u32 g_AgW2fNetTls08Val = 0;
extern __declspec(thread) u32 g_tlsWorkerId_w2fn;

extern NetStateTable_w2fn g_netState_w2fn;
extern u8 g_netLock_w2fn;
void (__fastcall* EnterCriticalSection_w2fn)(void*);
void (__fastcall* LeaveCriticalSection_w2fn)(void*);
void Sub_2f0bd0_w2fn(void* self);
}

// @decomp va=0x14030a1c0 size=112 status=cleaned symbol=sub_14030a1c0
extern "C" DECOMP_NOINLINE void sub_14030a1c0(void* self) {
    u32& wid = g_tlsWorkerId_w2fn;
    g_netState_w2fn.m_busyFlags[wid] = 1;
    EnterCriticalSection_w2fn(&g_netLock_w2fn);
    Sub_2f0bd0_w2fn(self);
    g_netState_w2fn.m_busyFlags[wid] = 0;
    LeaveCriticalSection_w2fn(&g_netLock_w2fn);
}
