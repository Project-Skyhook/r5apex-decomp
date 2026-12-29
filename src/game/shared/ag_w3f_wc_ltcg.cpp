// @decomp-ltcg
// Shared weapons and combat Squirrel effect wrapper with LTCG dead-arg elimination.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct SQValObj_w3f_sql {
    u32 type;
    u32 flags;
    union {
        s32 nInt;
        float fFloat;
        const char* str;
        void* pPtr;
    };
};

struct SQVM_w3f_sql {
    u8 pad00[0x58];
    SQValObj_w3f_sql* args;
};

static volatile u64 g_sink_w3f_sql;

static DECOMP_NOINLINE void PlayVecEffect_w3f_sql(void* self, const void* a, const void* b, float c, float d, s32 /*unused*/, bool flag) {
    g_sink_w3f_sql += reinterpret_cast<u64>(self) + reinterpret_cast<u64>(a) + reinterpret_cast<u64>(b) + static_cast<u32>(c + d) + static_cast<u32>(flag);
}

extern "C" __declspec(dllexport) void Keep_w3f_sql() {
    PlayVecEffect_w3f_sql(nullptr, nullptr, nullptr, 0.0f, 0.0f, 0, false);
}

// @decomp va=0x140a52670 size=172 status=cleaned symbol=SQ_CallPlayVecEffect_w3f
extern "C" DECOMP_NOINLINE s32 SQ_CallPlayVecEffect_w3f(void* self, SQVM_w3f_sql* vm) {
    SQValObj_w3f_sql* args = vm->args;
    const void* a = (args[1].type == 0x40000u) ? (reinterpret_cast<const u8*>(args) + 0x14) : nullptr;
    const void* b = (args[2].type == 0x40000u) ? (reinterpret_cast<const u8*>(args) + 0x24) : nullptr;
    float c;
    if (args[3].type & 0x4000000u) {
        c = (args[3].type == 0x5000002u) ? static_cast<float>(args[3].nInt) : args[3].fFloat;
    }
    float d;
    if (args[4].type & 0x4000000u) {
        d = (args[4].type == 0x5000002u) ? static_cast<float>(args[4].nInt) : args[4].fFloat;
    }
    s32 flag;
    if (args[5].type == 0x1000008u) {
        flag = args[5].nInt;
    }
    PlayVecEffect_w3f_sql(self, a, b, c, d, 0, flag != 1);
    return 0;
}
