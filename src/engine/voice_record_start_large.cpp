// Source Engine: Voice_RecordStart initializes codec capture and optional WAV/raw input buffers.

#include "tier0/platform.h"
#include <stdio.h>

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

struct VoiceCodec
{
    struct Methods
    {
        void *pad[5];
        void (*ResetState)(VoiceCodec *);
    } *vt;
};

extern VoiceCodec *g_pVoiceCodec;
extern int g_nVoiceInputBytes, g_nVoiceInputOffset;
extern double g_flVoiceInputStart;
extern "C" bool Voice_RecordStop_1402A2940();
extern "C" double VoiceTime_140466C00();

static FORCEINLINE void *AllocVoiceBuffer(size_t size)
{
    auto *heap = VoiceAllocator();
    return heap->vt->Alloc(heap, size);
}

static FORCEINLINE void ReadVoiceWave(const char *input)
{
    FILE *file = fopen(input, "rb");
    if (!file)
        return;

    int value;
    fseek(file, 22, SEEK_SET);
    fread(&value, 2, 1, file);
    fread(&value, 4, 1, file);
    fseek(file, 34, SEEK_SET);
    fread(&value, 2, 1, file);
    fseek(file, 40, SEEK_SET);
    fread(&value, 4, 1, file);
    g_nVoiceInputBytes = value;
    fread(&value, 4, 1, file);
    g_pVoiceInput = AllocVoiceBuffer(g_nVoiceInputBytes);
    if (!g_pVoiceInput)
    {
        fclose(file);
        return;
    }
    fread(g_pVoiceInput, g_nVoiceInputBytes, 1, file);
    fclose(file);
}

// @decomp va=0x1402a2700 symbol=Voice_RecordStart_1402A2700 status=cleaned name=Voice_RecordStart_1402A2700 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Voice_RecordStart_1402A2700(const char *uncompressed, const char *decompressed, const char *input)
{
    if (!g_pVoiceCodec)
        return false;

    Voice_RecordStop_1402A2940();
    g_pVoiceCodec->vt->ResetState(g_pVoiceCodec);
    if (input)
    {
        ReadVoiceWave(input);
        g_nVoiceInputOffset = 0;
        g_flVoiceInputStart = VoiceTime_140466C00();
    }
    if (uncompressed)
    {
        g_pVoiceUncompressed = AllocVoiceBuffer(1024 * 1024);
        g_nUncompressedBytes = 0;
        g_pUncompressedPath = uncompressed;
    }
    if (decompressed)
    {
        g_pVoiceDecompressed = AllocVoiceBuffer(1024 * 1024);
        g_nDecompressedBytes = 0;
        g_pDecompressedPath = decompressed;
    }

    g_bVoiceRecording = false;
    if (g_pVoiceRecorder)
        g_bVoiceRecording = g_pVoiceRecorder->vt->Start(g_pVoiceRecorder);
    return g_bVoiceRecording;
}
