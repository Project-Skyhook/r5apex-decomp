#include "tier0/pointer_bits.h"
#include <malloc.h>
#include <string.h>

namespace
{
struct Shader
{
    void** vtbl;
    const char* GetName()
    {
        return reinterpret_cast<const char* (__fastcall*)(Shader*)>(vtbl[0])(this);
    }
    const char* GetFallback(s32 mode)
    {
        return reinterpret_cast<const char* (__fastcall*)(Shader*, s32)>(vtbl[5])(this, mode);
    }
};

struct ShaderSystem
{
    void** vtbl;
    s32 GetCount()
    {
        return reinterpret_cast<s32 (__fastcall*)(ShaderSystem*)>(vtbl[0x60 / 8])(this);
    }
    void GetList(s32 first, s32 count, Shader** out)
    {
        reinterpret_cast<void (__fastcall*)(ShaderSystem*, s32, s32, Shader**)>(vtbl[0x68 / 8])(this, first, count, out);
    }
};

extern "C" ShaderSystem g_ShaderSystem_141985E20;
extern "C" s32 Compare_140466D30(const char*, const char*);
}

// @decomp va=0x1403c2eb0 size=262 status=cleaned symbol=FindShaderFallback name=FindShaderFallback subsys=materialsystem
extern "C" void FindShaderFallback(void* self, const char* name, char* outBuf, s32 outSize)
{
    (void)self;
    s32 n = g_ShaderSystem_141985E20.GetCount();
    Shader** list = static_cast<Shader**>(_alloca(((static_cast<size_t>(n) * sizeof(Shader*)) + 15) & ~static_cast<size_t>(15)));
    g_ShaderSystem_141985E20.GetList(0, n, list);
    const char* cur = name;
    const char* result;
    for (;;)
    {
        s32 i = 0;
        for (; i < n; ++i)
        {
            if (Compare_140466D30(cur, list[i]->GetName()) == 0)
            {
                break;
            }
        }
        if (i == n)
        {
            result = "BasicForceWireframe";
            break;
        }
        const char* fallback = list[i]->GetFallback(0);
        if (!fallback)
        {
            result = PointerOps::ThroughSimd(cur);
            break;
        }
        cur = fallback;
    }
    strncpy(outBuf, result, static_cast<size_t>(outSize));
    if (outSize > 0)
    {
        outBuf[outSize - 1] = '\0';
    }
}
