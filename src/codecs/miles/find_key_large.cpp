// Source Engine vscript (codecs/miles): Miles_FindKey implementation.
namespace
{
struct Entry
{
    unsigned __int64 key;
    void* value;
};

struct Bucket
{
    Entry* entries;
    char pad[16];
    int count;
};

struct Table
{
    Bucket* buckets;
    char pad[16];
    int count;
    char pad2[6];
    bool useMask;
    unsigned mask;
};

inline unsigned HashKey(const void* key, __int64 len, unsigned seed)
{
    const unsigned m = 0x5bd1e995;
    unsigned h = seed ^ (unsigned)len;
    const unsigned char* data = (const unsigned char*)key;

    while (len >= 4)
    {
        unsigned k = *(const unsigned*)data;
        k *= m;
        k ^= k >> 24;
        k *= m;

        h *= m;
        h ^= k;

        data += 4;
        len -= 4;
    }

    switch (len)
    {
    case 3:
        h ^= (unsigned)data[2] << 16;
    case 2:
        h ^= (unsigned)data[1] << 8;
    case 1:
        h ^= data[0];
        h *= m;
    }

    h ^= h >> 13;
    h *= m;
    h ^= h >> 15;
    return h;
}

inline bool FindEntry(Table* table, const unsigned __int64& key, unsigned* outIndex, int* outItem)
{
    unsigned hash = HashKey(&key, sizeof(key), 0);
    unsigned index;
    index = table->useMask ? hash & table->mask : hash % table->count;
    *outIndex = index;
    Bucket& bucket = table->buckets[int(index)];
    int count = bucket.count;
    int i = 0;
    for (i = 0; i < count; ++i)
    {
        if (bucket.entries[i].key == key)
            break;
    }
    if (i == count)
        return false;
    *outItem = i;
    return true;
}
}

// @decomp va=0x1410525d0 symbol=Miles_FindKey_1410525D0 status=cleaned name=Miles_FindKey subsys=audio_and_miles
extern "C" __declspec(noinline) int Miles_FindKey_1410525D0(Table* table, const unsigned __int64& key)
{
    unsigned index;
    int item = 0;
    if (FindEntry(table, key, &index, &item))
        return (index << 16) | item;
    return -1;
}
