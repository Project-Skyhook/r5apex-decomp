// Allocate a decoder and its optional aligned history window.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Config
{
    int size;
    int windowBits;
    u32 flags;
    u32 seedSize;
    const byte* seed;
};

extern "C" void ClearTable_14037BF20(void*);
extern "C" void ClearModel_140368B50(void*);

struct Table
{
    byte data[128];
    FORCEINLINE ~Table() { ClearTable_14037BF20(this); }
};

struct Model
{
    byte data[0xa8];
    FORCEINLINE ~Model() { ClearModel_140368B50(this); }
};

struct Decoder
{
    byte pad[0x490];
    Model model;
    u32 windowSize;
    byte* allocation;
    byte* window;
    byte state[0x40];
    Config config;
    byte gap[8];
    Table tablesA[64], tablesB[64], tableC, tablesD[2], tablesE[2], tableF;
    byte tail[0x720];
};

struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" byte* Alloc_14037A640(size_t, int);
extern "C" Decoder* Construct_140379670(void*);
extern "C" void Reset_1403695C0(Decoder*);
}

// @decomp va=0x14036a4d0 symbol=CreateDecoder_14036A4D0 status=cleaned name=CreateDecoder subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Decoder* CreateDecoder_14036A4D0(const Config* config)
{
    if (!config || config->size != sizeof(Config) || config->windowBits < 15 || config->windowBits > 29)
        goto invalid;
    if (config->seedSize)
    {
        if (config->flags & 1)
            goto invalid;
        if (!config->seed || config->seedSize > (1u << config->windowBits))
            goto invalid;
    }

    {
        void* storage = Alloc_14037A640(sizeof(Decoder), 0);
        Decoder* decoder = storage ? Construct_140379670(storage) : nullptr;
        if (!decoder)
            return nullptr;
        decoder->config = *config;
        u32 size;
        byte* window;
        if (decoder->config.flags & 1)
        {
            window = nullptr;
            decoder->allocation = window;
            size = 0;
        }
        else
        {
            size = 1u << decoder->config.windowBits;
            byte* data = Alloc_14037A640(size + 15, 0);
            decoder->allocation = data;
            if (!data)
            {
                decoder->~Decoder();
                if (!(u64(decoder) & 15))
                {
                    if (!g_Allocator_14D40B538)
                        g_Allocator_14D40B538 = GetAllocator_140462930();
                    g_Allocator_14D40B538->Free(decoder);
                }
                return nullptr;
            }
            window = reinterpret_cast<byte*>((u64(data) + 15) & ~15ull);
        }
        decoder->windowSize = size;
        _ReadWriteBarrier();
        decoder->window = window;
        Reset_1403695C0(decoder);
        return decoder;
    }

invalid:
    return nullptr;
}

