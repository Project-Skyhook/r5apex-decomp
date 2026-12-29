// Server CTemplate_SaveRestoreBlockHandler save helper.
namespace
{
struct Entity
{
    char* name;
    char* data;
};
struct EntityList
{
    Entity** memory;
    long long capacity;
    long long growSize;
    int count;
};
struct Save
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void WriteFields(Entity*, void*) = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Reserved8() = 0;
    virtual void Reserved9() = 0;
    virtual void WriteShort(short*, int) = 0;
    virtual void Reserved11() = 0;
    virtual void WriteInt(int*, int) = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void WriteString(const char*) = 0;
};
}
extern "C" int g_TemplateIndex_14D4ECC70;
extern "C" char g_TemplateMap_14172A250[];
extern "C" EntityList g_EntityList_165D2D4C0;

// @decomp va=0x140e1b4c0 symbol=SaveTemplates_140E1B4C0 status=cleaned name=CTemplate_SaveRestoreBlockHandler::SaveTemplates subsys=server_and_world
extern "C" void SaveTemplates_140E1B4C0(void*, Save* save)
{
    save->WriteInt(&g_TemplateIndex_14D4ECC70, 1);
    short count = (short)g_EntityList_165D2D4C0.count;
    save->WriteShort(&count, 1);
    for (int i = 0; i < count; ++i)
    {
        Entity* entity = g_EntityList_165D2D4C0.memory[i];
        save->WriteFields(entity, g_TemplateMap_14172A250);
        save->WriteString(entity->name);
        save->WriteString(entity->data);
    }
}
