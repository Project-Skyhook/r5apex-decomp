// Source Engine: Stops active voice recording and releases capture/codec buffers.

#include "tier0/platform.h"

struct VoiceHeap
{
    struct Methods
    {
        void *pad;
        void *(*Alloc)(VoiceHeap *, size_t);
        void *pad2[3];
        void (*Free)(VoiceHeap *, void *);
    } *vt;
};

struct VoiceRecorder
{
    struct Methods
    {
        void *pad[2];
        bool (*Start)(VoiceRecorder *);
        void (*Stop)(VoiceRecorder *);
    } *vt;
};

extern VoiceHeap *g_pVoiceHeap;
extern "C" VoiceHeap *GetVoiceHeap_140462930();
extern VoiceRecorder *g_pVoiceRecorder;
extern bool g_bVoiceRecording;
extern void *g_pVoiceInput, *g_pVoiceUncompressed, *g_pVoiceDecompressed;
extern const char *g_pUncompressedPath, *g_pDecompressedPath;
extern int g_nUncompressedBytes, g_nDecompressedBytes;

static FORCEINLINE VoiceHeap *VoiceAllocator()
{
    auto *heap = g_pVoiceHeap;
    if (!heap)
    {
        heap = GetVoiceHeap_140462930();
        g_pVoiceHeap = heap;
    }
    return heap;
}

struct VoiceFormat
{
    unsigned short format, channels;
    unsigned rate, bytesPerSecond;
    unsigned short align, bits;
};

extern VoiceFormat g_VoiceFormat;
extern "C" bool WriteWaveFile_1402A5130(const char *, const void *, int, int, int, int);

static FORCEINLINE void FreeVoiceBuffer(void *buffer)
{
    auto *heap = VoiceAllocator();
    heap->vt->Free(heap, buffer);
}

// @decomp va=0x1402a2940 symbol=Voice_RecordStop_1402A2940 status=cleaned name=Voice_RecordStop_1402A2940 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Voice_RecordStop_1402A2940()
{
    if (g_pVoiceInput)
    {
        FreeVoiceBuffer(g_pVoiceInput);
        g_pVoiceInput = nullptr;
    }
    if (g_pVoiceUncompressed)
    {
        WriteWaveFile_1402A5130(g_pUncompressedPath, g_pVoiceUncompressed, g_nUncompressedBytes,
            g_VoiceFormat.bits, g_VoiceFormat.channels, g_VoiceFormat.rate);
        FreeVoiceBuffer(g_pVoiceUncompressed);
        g_pVoiceUncompressed = nullptr;
    }
    if (g_pVoiceDecompressed)
    {
        WriteWaveFile_1402A5130(g_pDecompressedPath, g_pVoiceDecompressed, g_nDecompressedBytes,
            g_VoiceFormat.bits, g_VoiceFormat.channels, g_VoiceFormat.rate);
        FreeVoiceBuffer(g_pVoiceDecompressed);
        g_pVoiceDecompressed = nullptr;
    }
    if (g_pVoiceRecorder)
        g_pVoiceRecorder->vt->Stop(g_pVoiceRecorder);
    g_bVoiceRecording = false;
    return true;
}
