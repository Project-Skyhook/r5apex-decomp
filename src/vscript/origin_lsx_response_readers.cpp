// @decomp-flags /fp:precise
// Origin LSX XML response reader specializations.

#include "tier0/platform.h"
#include <string.h>
#include <stdlib.h>

// Origin SDK LSX response XML readers


namespace OriginLSXRead
{
    struct String
    {
        union
        {
            char* _ptr;
            char _buf[16];
        };
        u64 _size;
        u64 _cap;

        FORCEINLINE const char* c_str() const
        {
            const char* p = _buf;
            if (_cap >= 16)
                p = _ptr;
            return p;
        }
        FORCEINLINE bool empty() const { return _size == 0; }
    };

    struct XmlReader
    {
        virtual void V00();
        virtual void V01();
        virtual bool FirstChild();                        // +0x10
        virtual bool FindChild(const char* name);         // +0x18
        virtual void V04();
        virtual void V05();
        virtual void V06();
        virtual void V07();
        virtual void V08();
        virtual void V09();
        virtual bool HasAttr(const char* name);           // +0x50
        virtual const char* GetElemName();                // +0x58
        virtual void V0C();
        virtual const char* GetAttrValue();               // +0x68
        virtual const char* GetAttrByName(const char* n); // +0x70
    };

    bool ReadBody_1410ecb60(XmlReader* r, void* self);
    bool ReadBody_1410ecc10(XmlReader* r, void* self);
    bool ReadBody_1410ecc40(XmlReader* r, void* self);
    bool ReadBody_1410ecc70(XmlReader* r, void* self);
    bool ReadBody_1410ecc90(XmlReader* r, void* self);

    s32 Atoi_1411add80(const char* s);

    template<u64 BaseOff, const char* ElemName, bool (*ReadBodyFn)(XmlReader*, void*)>
    struct LSXResp
    {
        u8 pad[BaseOff];
        String m_rootElem;   // +BaseOff
        String m_sender;     // +BaseOff + 0x20
        String m_senderAttr; // +BaseOff + 0x40
        s32 m_id;            // +BaseOff + 0x60

        DECOMP_NOINLINE bool Read(XmlReader* r)
        {
            if (r->FirstChild() && strcmp(r->GetElemName(), "LSX") == 0 && r->FindChild(m_rootElem.c_str()))
            {
                if (r->HasAttr("id"))
                    m_id = Atoi_1411add80(r->GetAttrValue());
                const char* attrName = m_senderAttr.empty() ? "sender" : m_senderAttr.c_str();
                const char* val = r->GetAttrByName(attrName);
                if (val && strcmp(val, m_sender.c_str()) == 0 && r->FindChild(ElemName))
                    return ReadBodyFn(r, this);
            }
            return false;
        }
    };

    extern const char kAuthCode[] = "AuthCode";
    extern const char kErrorSuccess[] = "ErrorSuccess";
    extern const char kGetAllGameInfoResponse[] = "GetAllGameInfoResponse";
    extern const char kGetGameInfoResponse[] = "GetGameInfoResponse";
    extern const char kGetSettingResponse[] = "GetSettingResponse";
}

using namespace OriginLSXRead;

// @decomp va=0x1410ab980 symbol=?Read@?$LSXResp@$0CA@$1?kAuthCode@OriginLSXRead@@3QBDB$1?ReadBody_1410ecb60@2@YA_NPEAUXmlReader@2@PEAX@Z@OriginLSXRead@@QEAA_NPEAUXmlReader@2@@Z status=cleaned name=LSXResp_AuthCode::Read subsys=squirrel_vm
template bool LSXResp<0x20, kAuthCode, ReadBody_1410ecb60>::Read(XmlReader*);
// @decomp va=0x1410abab0 symbol=?Read@?$LSXResp@$0CI@$1?kErrorSuccess@OriginLSXRead@@3QBDB$1?ReadBody_1410ecc10@2@YA_NPEAUXmlReader@2@PEAX@Z@OriginLSXRead@@QEAA_NPEAUXmlReader@2@@Z status=cleaned name=LSXResp_ErrorSuccess::Read subsys=squirrel_vm
template bool LSXResp<0x28, kErrorSuccess, ReadBody_1410ecc10>::Read(XmlReader*);
// @decomp va=0x1410abbe0 symbol=?Read@?$LSXResp@$0OI@$1?kGetAllGameInfoResponse@OriginLSXRead@@3QBDB$1?ReadBody_1410ecc40@2@YA_NPEAUXmlReader@2@PEAX@Z@OriginLSXRead@@QEAA_NPEAUXmlReader@2@@Z status=cleaned name=LSXResp_GetAllGameInfoResponse::Read subsys=squirrel_vm
template bool LSXResp<0xE8, kGetAllGameInfoResponse, ReadBody_1410ecc40>::Read(XmlReader*);
// @decomp va=0x1410abd20 symbol=?Read@?$LSXResp@$0CA@$1?kGetGameInfoResponse@OriginLSXRead@@3QBDB$1?ReadBody_1410ecc70@2@YA_NPEAUXmlReader@2@PEAX@Z@OriginLSXRead@@QEAA_NPEAUXmlReader@2@@Z status=cleaned name=LSXResp_GetGameInfoResponse::Read subsys=squirrel_vm
template bool LSXResp<0x20, kGetGameInfoResponse, ReadBody_1410ecc70>::Read(XmlReader*);
// @decomp va=0x1410abe50 symbol=?Read@?$LSXResp@$0CA@$1?kGetSettingResponse@OriginLSXRead@@3QBDB$1?ReadBody_1410ecc90@2@YA_NPEAUXmlReader@2@PEAX@Z@OriginLSXRead@@QEAA_NPEAUXmlReader@2@@Z status=cleaned name=LSXResp_GetSettingResponse::Read subsys=squirrel_vm
template bool LSXResp<0x20, kGetSettingResponse, ReadBody_1410ecc90>::Read(XmlReader*);
