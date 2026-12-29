// Server CVScriptPreEntitySaveRestoreBlockHandler restore map clear helper.
namespace
{
struct Record
{
    char data[24];
    int count;
    int unused;
};
struct Node
{
    Node* next;
    Node* prev;
    char data[16];
};
struct RestoreMap
{
    void* table;
    Node* head;
    unsigned long long size;
};
}
extern "C" int g_RecordCount_1660AB298;
extern "C" Record* g_Records_1660AB280;
extern "C" RestoreMap g_RestoreMap_1660AB2A8;
extern "C" void* g_Pending_1660AB2F0;
extern "C" void DeleteNode_14117FCF0(void*, unsigned long long);
extern "C" void ResetBuckets_141052340(RestoreMap*, int);

// @decomp va=0x140e52190 symbol=ClearRestoreMap_140E52190 status=cleaned name=CVScriptPreEntitySaveRestoreBlockHandler::ClearRestoreMap subsys=server_and_world
extern "C" void ClearRestoreMap_140E52190(int* self)
{
    if (self[2])
    {
        g_Pending_1660AB2F0 = nullptr;
        int count = g_RecordCount_1660AB298;
        for (int i = 0; i < count; ++i)
            g_Records_1660AB280[i].count = 0;

        RestoreMap& map = g_RestoreMap_1660AB2A8;
        Node* node = map.head->next;
        map.head->next = map.head;
        map.head->prev = map.head;
        map.size = 0;
        while (node != map.head)
        {
            Node* next = node->next;
            DeleteNode_14117FCF0(node, sizeof(Node));
            node = next;
        }
        ResetBuckets_141052340(&map, 8);
    }
}
