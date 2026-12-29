// Client map-entity lump parser.
#include "tier0/platform.h"

namespace ClientMapEntityParse
{
struct CMapEntityParser
{
    const char* m_pCursor;     // +0x00
    u8 m_pad08[0x08];
    void* m_pResult;           // +0x10
};

struct IEntFactoryVtbl
{
    u8 m_pad00[0x10];
    void (*Destroy)(void* self);
};

struct CCreatedEnt
{
    u8 m_pad00[0x18];
    IEntFactoryVtbl* m_pVtbl;  // +0x18
};

extern "C" const char* ParseToken_14083B530(const char* src, char* token);
extern "C" s32 _stricmp(const char* a, const char* b);
extern "C" char* strncpy(char* dst, const char* src, size_t n);
extern "C" void Warning_140464C60(const char* fmt, ...);
extern "C" CCreatedEnt* CreateMapEntity_1407388A0();
extern "C" void LoadEntityKeyValues_1407D57A0(CCreatedEnt* ent, CMapEntityParser* parser);
extern "C" bool DispatchSpawn_140738D30(CCreatedEnt* ent);
} // namespace ClientMapEntityParse

using namespace ClientMapEntityParse;

// @decomp va=0x1407399f0 symbol=ParseMapEntity_1407399F0 status=cleaned name=ParseMapEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void* ParseMapEntity_1407399F0(CMapEntityParser* parser)
{
    char key[2048];
    char className[2048];
    const char* cursor = parser->m_pCursor;
    bool foundClass = false;

    while (cursor != nullptr)
    {
        key[0] = '\0';
        cursor = ParseToken_14083B530(cursor, key);
        if (key[0] == '}')
            break;

        bool isClass = (_stricmp(key, "classname") == 0);
        key[0] = '\0';
        if (isClass)
        {
            if (cursor)
                ParseToken_14083B530(cursor, key);
            strncpy(className, key, 2048);
            className[2047] = '\0';
            foundClass = true;
            break;
        }
        if (!cursor)
            break;
        cursor = ParseToken_14083B530(cursor, key);
    }

    if (!foundClass)
        Warning_140464C60("classname missing from entity!\n");

    CCreatedEnt* ent = CreateMapEntity_1407388A0();
    if (ent)
    {
        LoadEntityKeyValues_1407D57A0(ent, parser);
        if (!DispatchSpawn_140738D30(ent))
            ent->m_pVtbl->Destroy(&ent->m_pVtbl);
    }
    return parser->m_pResult;
}
