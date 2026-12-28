#include "tier0/platform.h"

// ============================================================================
// Source / RTech Playlists, RUI, Localization, & VoiceCodec Subsystems
// ============================================================================

extern "C" void Playlists_Load(const char* name);
extern "C" void operator_delete_sized(void* ptr, size_t size);
extern "C" __declspec(dllimport) int MultiByteToWideChar(uint32 codePage, uint32 flags, const char* src, int cbSrc, uint16* dst, int cchDst);

// ============================================================================
// Interfaces & Structures
// ============================================================================

struct VTableHolder
{
    void* vtable;
};

class IKeyValuesSystem
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual const char* GetStringForSymbol(int symbol) = 0; // +0x20
};

struct GlobalKeyValuesSystem
{
    IKeyValuesSystem* AsInterface() { return reinterpret_cast<IKeyValuesSystem*>(this); }
    void* vtable;
};

struct KeyValuesRaw
{
    uint8  m_pad00[3];
    uint8  m_iKeyNameCaseSensitive1; // +0x03
    uint8  m_pad04[0x26];
    uint16 m_iKeyNameCaseSensitive2; // +0x2A
};

class IFrameEncoder
{
public:
    virtual ~IFrameEncoder() = 0;                                                         // +0x00
    virtual bool Init(int quality, int sampleRate, int& rawBytes, int& encodedBytes) = 0; // +0x08
    virtual void Release() = 0;                                                           // +0x10
    virtual void EncodeFrame(const char* in, char* out) = 0;                              // +0x18
    virtual void DecodeFrame(const char* in, char* out) = 0;                              // +0x20
    virtual bool ResetState() = 0;                                                        // +0x28
};

struct VoiceCodec_Frame
{
    void*          vtable;            // +0x00
    uint8          m_pad08[0x808];
    IFrameEncoder* m_pEncoder;        // +0x810
    int32          m_nRawBytes;       // +0x818
    int32          m_nRawSamples;     // +0x81C
    int32          m_nEncodedBytes;   // +0x820
};

struct ConVarString
{
    uint8       m_pad00[0x58];
    const char* m_pszString; // +0x58
};

struct ConVarHolder
{
    int32         m_nFlags;   // +0x00
    uint8         m_pad04[0x0C];
    ConVarString* m_pParent;  // +0x10
};

// ============================================================================
// External Globals
// ============================================================================

extern "C" bool g_bPlaylistForceReload;
extern "C" KeyValuesRaw* g_pCurrentPlaylistKV;
extern "C" GlobalKeyValuesSystem g_KeyValuesSystem;

typedef void* (*CreateInterfaceFn)(const char* pName, int* pReturnCode);
extern "C" CreateInterfaceFn g_pPrimaryFactory;
extern "C" CreateInterfaceFn g_pFallbackFactory;

extern "C" ConVarHolder g_CvarRuiFontA;
extern "C" ConVarHolder g_CvarRuiFontB;
extern "C" const char* (*g_pfnRuiGetFontFace)(const char* a, const char* b);

extern "C" void* g_IVoiceCodec_vftable;
extern "C" void* g_VoiceCodec_Frame_vftable;
extern "C" void* g_IFrameEncoder_vftable;

// ============================================================================
// Matched Functions
// ============================================================================

// @decomp va=0x140364450 symbol=VoiceCodec_Frame_FlushCompressionBuffer status=cleaned name=VoiceCodec_Frame::FlushCompressionBuffer subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int VoiceCodec_Frame_FlushCompressionBuffer(const VoiceCodec_Frame* self)
{
    return self->m_nEncodedBytes;
}

// @decomp va=0x140279ce0 symbol=Playlists_Download_f status=cleaned name=Playlists_Download_f subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Playlists_Download_f()
{
    g_bPlaylistForceReload = true;
    Playlists_Load(NULL);
}

// @decomp va=0x140364460 symbol=VoiceCodec_Frame_ResetState status=cleaned name=VoiceCodec_Frame::ResetState subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool VoiceCodec_Frame_ResetState(VoiceCodec_Frame* self)
{
    if (self->m_pEncoder)
        return self->m_pEncoder->ResetState();
    return false;
}

// @decomp va=0x140364150 symbol=IVoiceCodec_ScalarDeletingDtor status=cleaned name=IVoiceCodec::`scalar_deleting_destructor' subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* IVoiceCodec_ScalarDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_IVoiceCodec_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x08);
    return self;
}

// @decomp va=0x1403644e0 symbol=IFrameEncoder_VectorDeletingDtor status=cleaned name=IFrameEncoder::`vector_deleting_destructor' subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* IFrameEncoder_VectorDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_IFrameEncoder_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x08);
    return self;
}

// @decomp va=0x1401fe4b0 symbol=Playlists_GetCurrent status=cleaned name=Playlists_GetCurrent subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* Playlists_GetCurrent()
{
    KeyValuesRaw* kv = g_pCurrentPlaylistKV;
    if (!kv)
        return "";
    int sym = ((int)kv->m_iKeyNameCaseSensitive2 << 8) | kv->m_iKeyNameCaseSensitive1;
    return g_KeyValuesSystem.AsInterface()->GetStringForSymbol(sym);
}

// @decomp va=0x1403bca30 symbol=TempCreateInterface status=cleaned name=TempCreateInterface subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* TempCreateInterface(const char* pName, int* pReturnCode)
{
    if (g_pPrimaryFactory)
    {
        void* ret = g_pPrimaryFactory(pName, pReturnCode);
        if (ret)
            return ret;
    }
    return g_pFallbackFactory(pName, pReturnCode);
}

// @decomp va=0x1403a6230 symbol=CLocalize_ConvertANSIToUCS2 status=cleaned name=CLocalize::ConvertANSIToUCS2 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CLocalize_ConvertANSIToUCS2(void* self, const char* ansi, uint16* unicode, int unicodeBufferSizeInBytes)
{
    size_t chars = (size_t)(int64)unicodeBufferSizeInBytes >> 1;
    int ret = MultiByteToWideChar(65001, 0, ansi, -1, unicode, (int)chars);
    unicode[chars - 1] = 0;
    return ret;
}

// @decomp va=0x140364480 symbol=VoiceCodec_Frame_ScalarDeletingDtor status=cleaned name=VoiceCodec_Frame::`scalar_deleting_destructor' subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* VoiceCodec_Frame_ScalarDeletingDtor(VoiceCodec_Frame* self, uint32 flags)
{
    self->vtable = &g_VoiceCodec_Frame_vftable;
    if (self->m_pEncoder)
        self->m_pEncoder->Release();
    self->vtable = &g_IVoiceCodec_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x828);
    return self;
}

// @decomp va=0x140544510 symbol=Rui_GetFontFace status=cleaned name=Rui_GetFontFace subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* Rui_GetFontFace()
{
    const char* s1;
    if (g_CvarRuiFontA.m_nFlags & 0x1000)
        s1 = "FCVAR_NEVER_AS_STRING";
    else
        s1 = g_CvarRuiFontA.m_pParent->m_pszString ? g_CvarRuiFontA.m_pParent->m_pszString : "";

    const char* s2;
    if (g_CvarRuiFontB.m_nFlags & 0x1000)
        s2 = "FCVAR_NEVER_AS_STRING";
    else
        s2 = g_CvarRuiFontB.m_pParent->m_pszString ? g_CvarRuiFontB.m_pParent->m_pszString : "";

    return g_pfnRuiGetFontFace(s2, s1);
}
