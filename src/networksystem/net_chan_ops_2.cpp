// @decomp-flags /fp:precise
// Source Engine networksystem: net stream init, Stryder stitch request, adjustor thunks, and sequence lookups.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <stdarg.h>

#pragma function(memset)

// ============================================================================
// Network Channel, Relay, MI Thunks & Request Ops (subsys=network)
// ============================================================================

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##a) VPAD4(n##b) VPAD4(n##c) VPAD4(n##d)

// ============================================================================
// Verified Exact Matches (9 functions, 1,030B)
// ============================================================================

struct NetStreamInitNet2
{
    int32  m_nType00;
    uint8  m_pad04[0x24];
    int32  m_n28;
    int32  m_n2C;
    uint8  m_pad30[0x10];
    void*  m_p40;
    uint8  m_pad48[0x0C];
    uint8  m_b54;
    uint8  m_pad55[3];
    uint32 m_nFlags58;
    uint8  m_pad5C[0x0C];
    void*  m_pFn68;
    void*  m_p70;
    int32  m_n78;
    uint32 m_pad7C;
    int32  m_n80;
};

extern "C" void NetStream_CbA();
extern "C" void NetStream_CbB();

// 1. 0x140350490 NetStream_InitContext (170B)
// @decomp va=0x140350490 symbol=NetStream_InitContext status=cleaned name=NetStream_InitContext subsys=network
extern "C" DECOMP_NOINLINE NetStreamInitNet2* NetStream_InitContext(
    NetStreamInitNet2* self, void* p40, int32 n78, void* p70, void* pFn68)
{
    memset(self, 0, 0x80);
    uint32 flags = self->m_nFlags58;
    self->m_n28 = 1;
    self->m_n2C = -1;
    self->m_n80 = -1;
    self->m_nType00 = 10;
    self->m_p40 = p40;
    self->m_n78 = n78;
    self->m_p70 = p70;
    self->m_pFn68 = pFn68;
    self->m_b54 = 0x80;
    if (pFn68 == (void*)NetStream_CbA || pFn68 == (void*)NetStream_CbB)
        flags |= 0x100;
    if (pFn68 == (void*)NetStream_CbA && n78 == 0)
        flags |= 0x400;
    self->m_nFlags58 = flags;
    return self;
}

// 2. 0x1402479e0 Stryder_StitchRequest (575B)
struct NetJsonBuf3
{
    void*  m_pBuf00;
    uint8  m_pad08[0x10];
    uint64 m_q18;
    int32  m_nLen20;
    uint32 m_pad24;
    uint8  m_b28;
    uint8  m_bFlags29;
    uint8  m_pad2A[6];
    int64  m_q30;
    uint64 m_q38;
};
struct ConVarStr58Net3
{
    uint8       m_pad00[0x58];
    const char* m_pszVal58;
};
struct KVValNet3
{
    uint8         m_pad00[8];
    const char*   m_pszStr08;
    const uint16* m_pwsz10;
    union { int32 m_nInt18; float m_fl18; };
    uint8         m_pad1C[0x0C];
    int8          m_nType28;
};

extern "C" void*  g_pStryderKVNet3;
extern "C" uint64 g_nStryderIdNet3;
extern "C" uint32 g_nCvarBuildFlagsNet3;
extern "C" ConVarStr58Net3* g_pCvarBuildNet3;
extern "C" KVValNet3*  Net3_KVFindKey(void* kv, const char* name, bool bCreate);
extern "C" int32       Net3_Atoi(const char* s);
extern "C" int32       Net3_Wtoi(const uint16* s);
extern "C" void        Net3_BufPrintf(NetJsonBuf3* buf, const char* fmt, ...);
extern "C" void        Net3_JsonWriteStr(NetJsonBuf3* buf, const char* key, const char* val);
extern "C" const char* Net3_GetPlatformStr();

// @decomp va=0x1402479e0 symbol=Stryder_StitchRequest status=cleaned name=Stryder_StitchRequest subsys=network
extern "C" DECOMP_NOINLINE void Stryder_StitchRequest(NetJsonBuf3* buf)
{
    const char* plat = Net3_GetPlatformStr();
    uint64 stryderId = g_nStryderIdNet3;
    int32 val;
    if (g_pStryderKVNet3)
    {
        KVValNet3* kv = Net3_KVFindKey(g_pStryderKVNet3, "versionNum", false);
        if (kv)
        {
            switch (kv->m_nType28)
            {
            case 1: val = Net3_Atoi(kv->m_pszStr08); break;
            case 3: val = (int32)kv->m_fl18; break;
            case 5: val = Net3_Wtoi(kv->m_pwsz10); break;
            case 7: val = 0; break;
            default: val = kv->m_nInt18; break;
            }
        }
        else
        {
            val = 0;
        }
    }
    else
    {
        val = 0;
    }
    Net3_BufPrintf(buf, "--------------0xKhTmLbOuNdArY\r\n");
    Net3_BufPrintf(buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "vmt");
    Net3_BufPrintf(buf, "%lld\r\n", 1);
    Net3_BufPrintf(buf, "--------------0xKhTmLbOuNdArY\r\n");
    Net3_BufPrintf(buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "cdll");
    Net3_BufPrintf(buf, "%lld\r\n", -1);
    Net3_BufPrintf(buf, "--------------0xKhTmLbOuNdArY\r\n");
    Net3_BufPrintf(buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "prot");
    Net3_BufPrintf(buf, "%lld\r\n", 0x211);
    Net3_BufPrintf(buf, "--------------0xKhTmLbOuNdArY\r\n");
    Net3_BufPrintf(buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "mprot");
    Net3_BufPrintf(buf, "%llu\r\n", 1);
    Net3_JsonWriteStr(buf, "build", plat);
    const char* buildStr = (g_nCvarBuildFlagsNet3 & 0x1000)
        ? "FCVAR_NEVER_AS_STRING"
        : (g_pCvarBuildNet3->m_pszVal58 ? g_pCvarBuildNet3->m_pszVal58 : "");
    Net3_JsonWriteStr(buf, "filter", buildStr);
    Net3_BufPrintf(buf, "--------------0xKhTmLbOuNdArY\r\n");
    Net3_BufPrintf(buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "pVer");
    Net3_BufPrintf(buf, "%llu\r\n", stryderId);
    Net3_BufPrintf(buf, "--------------0xKhTmLbOuNdArY\r\n");
    Net3_BufPrintf(buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "pVNum");
    Net3_BufPrintf(buf, "%lld\r\n", (int64)val);
}

// 3-6. CClientState & CClient MI Adjustor Thunks (4 x 9B = 36B)
class IClStateB0 { public: virtual void v0() = 0; };
class IClStateB1 { public: virtual void v0() = 0; };
class IClStateB2 { public: virtual void v0() = 0; };
class IClStateB3 { public: virtual void v0() = 0; };

extern "C" void ClientState_DtorImpl(void* p);
class CClientStateMI : public IClStateB0, public IClStateB1, public IClStateB2, public IClStateB3
{
public:
    DECOMP_NOINLINE void v0() override;
};
DECOMP_NOINLINE void CClientStateMI::v0() { ClientState_DtorImpl(this); }
CClientStateMI g_ClientStateMI_Force;

// @decomp va=0x1402da09c symbol=?v0@CClientStateMI@@W7EAAXXZ status=cleaned name=CClientStateMI::v0_adj8 subsys=network
// @decomp va=0x1402da0a8 symbol=?v0@CClientStateMI@@WBA@EAAXXZ status=cleaned name=CClientStateMI::v0_adj16 subsys=network
// @decomp va=0x1402da0b4 symbol=?v0@CClientStateMI@@WBI@EAAXXZ status=cleaned name=CClientStateMI::v0_adj24 subsys=network

class IClObjB0 { public: virtual void v0() = 0; };
class IClObjB1 { public: virtual void v0() = 0; };
extern "C" void ClientObj_DtorImpl(void* p);
class CClientObjMI : public IClObjB0, public IClObjB1
{
public:
    DECOMP_NOINLINE void v0() override;
};
DECOMP_NOINLINE void CClientObjMI::v0() { ClientObj_DtorImpl(this); }
CClientObjMI g_ClientObjMI_Force;

// @decomp va=0x140316a98 symbol=?v0@CClientObjMI@@W7EAAXXZ status=cleaned name=CClientObjMI::v0_adj8 subsys=network

// 7. 0x140313d40 CVEngineServer::vfunc_1 (35B)
class IMapValidatorNet2
{
public:
    VPAD16(0)
    virtual void v16() = 0;
    virtual bool IsMapValid88(const char* name, int32 flags) = 0; // +0x88
};
extern "C" uint8 g_MapValidatorNet2Raw[16];
// @decomp va=0x140313d40 symbol=CVEngineServer_IsMapValid status=cleaned name=CVEngineServer::IsMapValid subsys=network
extern "C" DECOMP_NOINLINE int32 CVEngineServer_IsMapValid(void* self, const char* mapName)
{
    (void)self;
    return (int32)((IMapValidatorNet2*)g_MapValidatorNet2Raw)->IsMapValid88(mapName, 0);
}

// 8-9. 0x14033de70 (107B, leaf) & 0x14033dee0 (107B, leaf)
struct NetMdlSeqD0_N2
{
    uint8 pad00[0x70];
    int32 nVal70;
    int32 nVal74;
    uint8 pad78[0x58];
};
static_assert(sizeof(NetMdlSeqD0_N2) == 0xD0, "NetMdlSeqD0_N2");
struct NetMdlHdr_N2
{
    uint8  pad00[0xC0];
    uint32 nCountC0;
    int32  nOffC4;
};
struct NetMdlExtRec18_N2
{
    int32          nGrpIdx00;
    uint32         pad04;
    NetMdlSeqD0_N2* pSeq08;
    uint64         pad10;
};
static_assert(sizeof(NetMdlExtRec18_N2) == 0x18, "NetMdlExtRec18_N2");
struct NetMdlGrpF0_N2
{
    uint8  pad00[0xB0];
    int32* pMapB0;
    uint8  padB8[0x38];
};
static_assert(sizeof(NetMdlGrpF0_N2) == 0xF0, "NetMdlGrpF0_N2");
struct NetMdlExt_N2
{
    uint64             pad00;
    NetMdlExtRec18_N2* pRecs08;
    uint8              pad10[0x58];
    NetMdlGrpF0_N2*    pGrps68;
};
struct NetMdlWrap_N2
{
    uint64        pad00;
    NetMdlHdr_N2* pHdr08;
    NetMdlExt_N2* pExt10;
};

// @decomp va=0x14033de70 symbol=NetMdl_GetSeqVal70 status=cleaned name=NetMdl_GetSeqVal70 subsys=network
extern "C" DECOMP_NOINLINE int32 NetMdl_GetSeqVal70(NetMdlWrap_N2* self, uint32 idx)
{
    NetMdlExt_N2* ext = self->pExt10;
    NetMdlSeqD0_N2* seq;
    if (!ext)
    {
        NetMdlHdr_N2* hdr = self->pHdr08;
        int32 i = (idx < hdr->nCountC0) ? (int32)idx : 0;
        seq = (NetMdlSeqD0_N2*)((uint8*)hdr + (int64)i * 0xD0 + hdr->nOffC4);
    }
    else
    {
        NetMdlExtRec18_N2* rec = &ext->pRecs08[(int32)idx];
        seq = rec->pSeq08;
        int32 v = seq->nVal70;
        if (v != 0)
            return ext->pGrps68[rec->nGrpIdx00].pMapB0[v - 1] + 1;
    }
    return seq->nVal70;
}

// @decomp va=0x14033dee0 symbol=NetMdl_GetSeqVal74 status=cleaned name=NetMdl_GetSeqVal74 subsys=network
extern "C" DECOMP_NOINLINE int32 NetMdl_GetSeqVal74(NetMdlWrap_N2* self, uint32 idx)
{
    NetMdlExt_N2* ext = self->pExt10;
    NetMdlSeqD0_N2* seq;
    if (!ext)
    {
        NetMdlHdr_N2* hdr = self->pHdr08;
        int32 i = (idx < hdr->nCountC0) ? (int32)idx : 0;
        seq = (NetMdlSeqD0_N2*)((uint8*)hdr + (int64)i * 0xD0 + hdr->nOffC4);
    }
    else
    {
        NetMdlExtRec18_N2* rec = &ext->pRecs08[(int32)idx];
        seq = rec->pSeq08;
        int32 v = seq->nVal74;
        if (v != 0)
            return ext->pGrps68[rec->nGrpIdx00].pMapB0[v - 1] + 1;
    }
    return seq->nVal74;
}
