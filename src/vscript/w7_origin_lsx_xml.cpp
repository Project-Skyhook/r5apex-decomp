// @decomp-flags /EHsc /GS /fp:precise
// Origin SDK LSX XML message serializers and readers

#include "tier0/platform.h"
#include <string.h>

namespace OriginXml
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

        String(const String&);
        const char* c_str() const { const char* p = _buf; if (_cap >= 16) p = _ptr; return p; }
        bool empty() const { return _size == 0; }
    };

    s32 FormatSprintf(char* dst, const char* fmt, ...);
    char* Itoa(s32 val, char* buf, u64 size, s32 radix);

    struct XmlWriter
    {
        u8 _buf[0x100D0];

        FORCEINLINE XmlWriter() { memset(this, 0, sizeof(*this)); Init(); }
        void Init();
        ~XmlWriter() noexcept;

        void BeginElem(const char* name);
        void AddAttr(const char* name, const char* val);
        bool HasVersionAttr();
        void EndElem();
        const String& GetOutput();
    };

    void WriteBody_F79D0(XmlWriter* w, const void* msg);
    void WriteBody_F7A00(XmlWriter* w, const void* msg);
    void WriteBody_F7A90(XmlWriter* w, const void* msg);
    void WriteBody_F7AC0(XmlWriter* w, const void* msg);
    void WriteBody_F7B20(XmlWriter* w, const void* msg);
    void WriteBody_F7BA0(XmlWriter* w, const void* msg);

    struct LSXReqHeader
    {
        u64 _f00;
        String _elemName;    // +0x08
        String _recipient;   // +0x28
        String _recipAttr;   // +0x48
    };

    template<void (*WriteBodyFn)(XmlWriter*, const void*), u64 HeaderOff = 0>
    struct LSXSerializer
    {
        u8 _prefix[HeaderOff];
        LSXReqHeader h;

        DECOMP_NOINLINE String Serialize(u64 id) const
        {
            XmlWriter w;
            w.BeginElem("LSX");
            w.BeginElem(h._elemName.c_str());
            const char* attrName = h._recipAttr.empty() ? "recipient" : h._recipAttr.c_str();
            w.AddAttr(attrName, h._recipient.c_str());
            char idBuf[56];
            FormatSprintf(idBuf, "%llu", id);
            w.AddAttr("id", idBuf);
            WriteBodyFn(&w, this);
            char verBuf[16];
            Itoa(3, verBuf, 16, 10);
            if (w.HasVersionAttr())
                w.AddAttr("version", verBuf);
            w.EndElem();
            return w.GetOutput();
        }
    };

    template<void (*WriteBodyFn)(XmlWriter*, const void*)>
    struct LSXSerializer0
    {
        LSXReqHeader h;

        DECOMP_NOINLINE String Serialize(u64 id) const
        {
            XmlWriter w;
            w.BeginElem("LSX");
            w.BeginElem(h._elemName.c_str());
            const char* attrName = h._recipAttr.empty() ? "recipient" : h._recipAttr.c_str();
            w.AddAttr(attrName, h._recipient.c_str());
            char idBuf[56];
            FormatSprintf(idBuf, "%llu", id);
            w.AddAttr("id", idBuf);
            WriteBodyFn(&w, this);
            char verBuf[16];
            Itoa(3, verBuf, 16, 10);
            if (w.HasVersionAttr())
                w.AddAttr("version", verBuf);
            w.EndElem();
            return w.GetOutput();
        }
    };
}

using namespace OriginXml;

// @decomp va=0x1410b0470 symbol=?Serialize@?$LSXSerializer0@$1?WriteBody_F79D0@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z@OriginXml@@QEBA?AUString@2@_K@Z status=matched name=SerializeLSXMessage_F79D0 subsys=squirrel_vm
template String LSXSerializer0<WriteBody_F79D0>::Serialize(u64) const;
// @decomp va=0x1410b05f0 symbol=?Serialize@?$LSXSerializer@$1?WriteBody_F7A00@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z$0DI@@OriginXml@@QEBA?AUString@2@_K@Z status=matched name=SerializeLSXMessage_F7A00 subsys=squirrel_vm
template String LSXSerializer<WriteBody_F7A00, 0x38>::Serialize(u64) const;
// @decomp va=0x1410b0770 symbol=?Serialize@?$LSXSerializer0@$1?WriteBody_F7A90@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z@OriginXml@@QEBA?AUString@2@_K@Z status=matched name=SerializeLSXMessage_F7A90 subsys=squirrel_vm
template String LSXSerializer0<WriteBody_F7A90>::Serialize(u64) const;
// @decomp va=0x1410b08f0 symbol=?Serialize@?$LSXSerializer0@$1?WriteBody_F7AC0@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z@OriginXml@@QEBA?AUString@2@_K@Z status=matched name=SerializeLSXMessage_F7AC0 subsys=squirrel_vm
template String LSXSerializer0<WriteBody_F7AC0>::Serialize(u64) const;
// @decomp va=0x1410b0a70 symbol=?Serialize@?$LSXSerializer0@$1?WriteBody_F7B20@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z@OriginXml@@QEBA?AUString@2@_K@Z status=matched name=SerializeLSXMessage_F7B20 subsys=squirrel_vm
template String LSXSerializer0<WriteBody_F7B20>::Serialize(u64) const;
// @decomp va=0x1410b0bf0 symbol=?Serialize@?$LSXSerializer0@$1?WriteBody_F7BA0@OriginXml@@YAXPEAUXmlWriter@2@PEBX@Z@OriginXml@@QEBA?AUString@2@_K@Z status=matched name=SerializeLSXMessage_F7BA0 subsys=squirrel_vm
template String LSXSerializer0<WriteBody_F7BA0>::Serialize(u64) const;
