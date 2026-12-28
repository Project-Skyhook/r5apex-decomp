// Client entities hunt batch 1: clones & clean small functions (Wave 8)
#include <stdint.h>
#include <string.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t  s32;
typedef int64_t  s64;

struct H1_Shared {
    u8 _pad0[0x4428];
    void* m_pErr;
    u8 _pad1[8];
    s32 m_nError;
};

struct H1_VM {
    u8 _pad0[0x60];
    H1_Shared* m_pShared;
};

struct H1_SQArg {
    u64 val;
    u32 pad;
    u32 type;
};

struct H1_Vtbl7F {
    u8 _pad[0x518];
    bool (*Check)(void*);
};

struct H1_Obj7F {
    H1_Vtbl7F* vtbl;
    u8 _pad[0x9fc];
    s32 f_a04;
    u8 _pad2[0xe0];
    s32 f_ae8;
};

struct H1_SettingDesc {
    u16 m_nType;
    u16 _pad;
    u32 m_nOffset; // low 24 bits
};

struct H1_Globals {
    u8 _pad0[0x10];
    float curtime;
    u8 _pad1[0x14];
    float time28;
    u8 _pad2[0x10];
    s32 state3c;
};

struct H1_Vec {
    float x, y, z;
};

struct H1_Vec4 {
    float x, y, z, w;
};

struct H1_LinkNode {
    u32 m_nTag;
    u8 _pad[0x2c];
    H1_LinkNode* m_pNext;
};

struct H1_FilterVec {
    u64* m_pData;
    u8 _pad[0x98];
    s64 m_nCount;
};

struct H1_FreeList {
    u8 _pad[8];
    u8* m_pData;
    u8 _pad2[0x12];
    u16 m_nCount;
    u16 m_nHead;
};

struct H1_ModEntry {
    u8 _pad[0x10];
    u64 m_nKey;
    u8 _pad2[8];
    void* m_pVal;
    u8 _pad3[8];
};

extern "C" {
extern const char s_h1Empty[];          // 0x141324120
extern const char s_h1NotType[];        // 0x141478e68
extern const char s_h1NoExist[];        // 0x141478e40
extern const char s_h1TypeInt[];        // 0x14131fdf8
extern const char s_h1TypePtr[];        // 0x14131fe18
extern const char s_h1GrappleOff[];     // 0x14145ac78
extern const char s_h1ScrOffCli[];      // 0x14145b4a0
extern const char s_h1ScrOff[];         // 0x14145b630
extern const char s_h1Convar[];         // 0x1413ae024
extern const char s_h1LungePitch[];     // 0x14145afa8
extern const char s_h1LungeFly[];       // 0x14145a6e0
extern const char s_h1IdxRange[];       // 0x14145b850
extern const char s_h1EmptyTbl[];       // 0x1414624d0

extern void* g_h1AF590;                 // 0x1422c7600
extern u8 g_h1B13D0;                    // 0x14171dc2e
extern u8 g_h1B05F0_a;                  // 0x14d415088
extern u64 g_h1B05F0_b;                 // 0x14d415058
extern u64 g_h1B05F0_c;                 // 0x14d415130
extern u8* g_h1GameUI;                  // 0x14d4dcfe8
extern s32 g_h1AF890;                   // 0x14d4d96e4
extern u8* g_h1AiTbl;                   // 0x16570c5c0
extern u32 g_h1StateOff;                // 0x1423880e0
extern u8* g_h1StatePtrs[];             // 0x16859d630
extern s32 g_h1SlotCnt;                 // 0x168592dd4
extern void* g_h1Slots[];               // 0x168590e00
extern H1_Globals* g_h1Globals;         // 0x14171f448
extern u8 g_h1HashTbl[];                // 0x16723fb30
extern void* g_h1SQVM;                  // 0x14d4151f0
extern u8 g_h1Callbacks[];              // 0x14171ff48

H1_SettingDesc* H1_FindSetting(void* tbl, const char* name);    // 0x140fb3e00
void  H1_Warning(const char* fmt, ...);                         // 0x1408ddb70
void  H1_Throw(void* err, H1_VM* v);                            // 0x141055b50
void  H1_GetPair(void* ctx, u8** a, u8** b);                    // 0x140a61020
float H1_905449(u8* a);                                         // 0x140a50aa0
float H1_905849(u8* a);                                         // 0x140a59fd0
void  H1_71C660(void* p);                                       // 0x14071c660
void  H1_71C970(s32 x);                                         // 0x14071c970
s32   H1_4748F0(H1_LinkNode* n, s32 z);                         // 0x1404748f0
float H1_474A20(H1_LinkNode* n, s32 z);                         // 0x140474a20
void  H1_93AC20(u8* self, s32 dir);                             // 0x14093ac20
void  H1_29DFF0(u8* self, bool b);                              // 0x14029dff0
void  H1_29E590(u8* self, bool b);                              // 0x14029e590
void  H1_29EB20(u8* self, bool b);                              // 0x14029eb20
void  H1_9EF160(void* p, s32 a, s32 sz, u64* out);              // 0x1409ef160
bool  H1_84BE90(u8* self);                                      // 0x14084be90
void  H1_84A4A0(u8* self);                                      // 0x14084a4a0
void  H1_SQCall(void* vm, void* fn, H1_SQArg* args, s32 n, void* ret, void* ctx); // 0x141055bf0
bool  H1_IsLunging(u8* self);                                   // 0x140869210
void  H1_868F80(u8* self);                                      // 0x140868f80
void* H1_4847A0(void);                                          // 0x1404847a0
void  H1_487680(void* a, void* b, void* c);                     // 0x140487680
s32   H1_5B9410(const char* name);                              // 0x1405b9410
s32   H1_92B210(void* ui);                                      // 0x14092b210
void* H1_C5BED0(void* a, void* b, void* c, void* d, void* e, void* f); // 0x140c5bed0
void  H1_90D340(void* p);                                       // 0x14090d340
void  H1_61AAE0(u8* self);                                      // 0x14061aae0
void  H1_C47320(void* dst, void* src);                          // 0x140c47320
void  H1_9292C0(u8* self);                                      // 0x1409292c0
void  H1_4A6640(u8* self);                                      // 0x1404a6640

static __forceinline s32 H1_FinishVoid(H1_VM* v) {
    if (!v->m_pShared->m_nError)
        return 0;
    H1_Throw(v->m_pShared->m_pErr, v);
    return -1;
}



// @decomp va=0x1407af590 symbol=H1_7AF590 status=cleaned name=sub_1407af590 subsys=client_entities
s32 H1_7AF590(H1_VM* v) {
    g_h1AF590 = nullptr;
    return H1_FinishVoid(v);
}




// @decomp va=0x14088e820 symbol=H1_88E820 status=cleaned name=ScriptMoverLightweight_Client::vfunc_260 subsys=client_entities
bool H1_88E820(u8* self) {
    if (!self[0x1544])
        return false;
    if (self[0x1440])
        return false;
    if (self[0x1534])
        return false;
    return (u32)(*(s32*)(self + 0x1444) - 1) <= 4u;
}

// @decomp va=0x14088e850 symbol=H1_88E850 status=cleaned name=ScriptMoverLightweight_Client::vfunc_261 subsys=client_entities
bool H1_88E850(u8* self) {
    if (!self[0x1544])
        return false;
    if (self[0x1440])
        return false;
    if (self[0x1534])
        return false;
    return (u32)(*(s32*)(self + 0x14f4) - 1) <= 3u;
}

// @decomp va=0x14087f900 symbol=H1_87F900 status=cleaned name=sub_14087f900 subsys=client_entities
s32 H1_87F900(H1_Obj7F* self) {
    if (!self->vtbl->Check(self))
        return 0;
    return self->f_a04;
}

// @decomp va=0x14087f930 symbol=H1_87F930 status=cleaned name=sub_14087f930 subsys=client_entities
s32 H1_87F930(H1_Obj7F* self) {
    if (!self->vtbl->Check(self))
        return 0;
    return self->f_ae8;
}



// @decomp va=0x1407b4e80 symbol=H1_7B4E80 status=cleaned name=sub_1407b4e80 subsys=client_entities
u8* H1_7B4E80(u8* cmd) {
    u64 pad = (u64)(-(s32)(uintptr_t)cmd) & 7;
    u8* base = cmd + pad;
    H1_71C660(*(void**)(base + 8));
    return base + 0x10;
}

// @decomp va=0x1407b4ed0 symbol=H1_7B4ED0 status=cleaned name=sub_1407b4ed0 subsys=client_entities
u8* H1_7B4ED0(u8* cmd) {
    u64 pad = (u64)(-(s32)(uintptr_t)cmd) & 7;
    u8* base = cmd + pad;
    H1_71C970(*(s32*)(base + 4));
    return base + 8;
}

// @decomp va=0x14084bdb0 symbol=H1_84BDB0 status=cleaned name=sub_14084bdb0 subsys=client_entities
s32 H1_84BDB0(u8* self, u32 tag, s32 defVal) {
    for (H1_LinkNode* n = *(H1_LinkNode**)(self + 0x38); n; n = n->m_pNext) {
        if ((n->m_nTag & 0xffffffu) == tag)
            return H1_4748F0(n, 0);
    }
    return defVal;
}

// @decomp va=0x14084bde0 symbol=H1_84BDE0 status=cleaned name=sub_14084bde0 subsys=client_entities
float H1_84BDE0(u8* self, u32 tag, float defVal) {
    for (H1_LinkNode* n = *(H1_LinkNode**)(self + 0x38); n; n = n->m_pNext) {
        if ((n->m_nTag & 0xffffffu) == tag)
            return H1_474A20(n, 0);
    }
    return defVal;
}



// @decomp va=0x14085f330 symbol=H1_85F330 status=cleaned name=sub_14085f330 subsys=client_entities
bool H1_85F330(u8* self) {
    if (!self[0x31a8]) {
        s32 s = *(s32*)(*(u8**)(self + 0x2240) + g_h1StateOff);
        if (s != 1 && s != 3)
            return false;
    }
    return *(bool*)(self + 0x2f00);
}


// @decomp va=0x14093b5e0 symbol=H1_93B5E0 status=cleaned name=BaseModUI::DropDownMenu::vfunc_113 subsys=client_entities
void H1_93B5E0(u8* self, s32 dir) {
    if (dir > 0) {
        if (self[0x3f4])
            H1_93AC20(self, 0);
    } else if (dir < 0) {
        if (self[0x3f4])
            H1_93AC20(self, 1);
    }
}

// @decomp va=0x140914a80 symbol=H1_914A80 status=cleaned name=sub_140914a80 subsys=client_entities
void H1_914A80(u8* self) {
    if (self[0x10050])
        H1_29DFF0(self, true);
    else if (self[0x10051])
        H1_29E590(self, true);
    else
        H1_29EB20(self, true);
}



// @decomp va=0x140867d40 symbol=H1_867D40 status=cleaned name=sub_140867d40 subsys=client_entities
u8* H1_867D40(u8* self) {
    u8* data = *(u8**)(self + 0x2240);
    return g_h1StatePtrs[*(s32*)(data + g_h1StateOff)];
}


// @decomp va=0x1408681d0 symbol=H1_8681D0 status=cleaned name=C_Player::vfunc_152 subsys=client_entities
bool H1_8681D0(u8* self) {
    s32 s = *(s32*)(*(u8**)(self + 0x2240) + g_h1StateOff);
    return s == 1 || s == 3;
}










// @decomp va=0x140869090 symbol=H1_869090 status=cleaned name=sub_140869090 subsys=client_entities
void H1_869090(u8* self, bool lock) {
    if (!H1_IsLunging(self)) {
        H1_Warning(s_h1LungePitch);
        return;
    }
    self[0x3b11] = lock;
}

// @decomp va=0x140869060 symbol=H1_869060 status=cleaned name=sub_140869060 subsys=client_entities
void H1_869060(u8* self) {
    if (!H1_IsLunging(self)) {
        H1_Warning(s_h1LungeFly);
        return;
    }
    self[0x3b10] = 1;
}

// @decomp va=0x1408692a0 symbol=H1_8692A0 status=cleaned name=sub_1408692a0 subsys=client_entities
bool H1_8692A0(u8* self) {
    if (!H1_IsLunging(self))
        return false;
    return self[0x3ae0] == 0;
}

// @decomp va=0x1408692d0 symbol=H1_8692D0 status=cleaned name=sub_1408692d0 subsys=client_entities
bool H1_8692D0(u8* self) {
    if (!H1_IsLunging(self))
        return false;
    return *(bool*)(self + 0x3ae0);
}


// @decomp va=0x1407abc30 symbol=H1_7ABC30 status=cleaned name=sub_1407abc30 subsys=client_entities
s32 H1_7ABC30(H1_VM* v) {
    g_h1GameUI[0x2fe] = 1;
    return H1_FinishVoid(v);
}


// @decomp va=0x1407aec60 symbol=H1_7AEC60 status=cleaned name=sub_1407aec60 subsys=client_entities
s32 H1_7AEC60(H1_VM* v) {
    return H1_FinishVoid(v);
}

// @decomp va=0x1407a0010 symbol=H1_7A0010 status=cleaned name=sub_1407a0010 subsys=client_entities
void H1_7A0010(s32 idx) {
    void* fn = *(void**)(g_h1Callbacks + (s64)idx * 0x20);
    if (fn)
        H1_SQCall(g_h1SQVM, fn, nullptr, 0, nullptr, nullptr);
}

// @decomp va=0x140868350 symbol=H1_868350 status=cleaned name=sub_140868350 subsys=client_entities
void H1_868350(u8* self) {
    self[0x2c7c] = 0;
    *(s32*)(self + 0x2c80) = 0;
    self[0x2c94] = 0;
    H1_868F80(self);
    *(s32*)(self + 0x2c90) = 0;
    self[0x1bdd] = 0;
}


// @decomp va=0x1407886f0 symbol=H1_7886F0 status=cleaned name=sub_1407886f0 subsys=client_entities
void H1_7886F0(void* p) {
    void* ui = g_h1GameUI;
    H1_487680(H1_4847A0(), ui, p);
}

// @decomp va=0x1408b27d0 symbol=H1_8B27D0 status=cleaned name=sub_1408b27d0 subsys=client_entities
s32 H1_8B27D0(const char* name) {
    if (name && *name)
        return H1_5B9410(name);
    H1_Warning(s_h1EmptyTbl);
    return -1;
}




// @decomp va=0x1408978d0 symbol=H1_8978D0 status=cleaned name=C_ScriptMoverTrainNode::vfunc_8 subsys=client_entities
void H1_8978D0(u8* self) {
    H1_61AAE0(self);
    *(s32*)(self + 0x9f8) = self[0x9ec];
}

// @decomp va=0x140867de0 symbol=H1_867DE0 status=cleaned name=sub_140867de0 subsys=client_entities
s32 H1_867DE0(u8* self, void* dst) {
    H1_C47320(dst, self + 0x2240);
    return 1;
}

}
