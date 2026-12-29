// Source Engine vscript (codecs/miles): Miles_FindBucketItem implementation.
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

inline bool FindEntry(Table* table, const unsigned __int64& key, int& index, int& item)
{
    unsigned hash = HashKey(&key, sizeof(key), 0);
    index = table->useMask ? hash & table->mask : hash % table->count;
    Bucket& bucket = table->buckets[index];
    int i;
    for (i = 0; i < bucket.count; ++i)
    {
        if (bucket.entries[i].key == key)
            break;
    }
    if (i == bucket.count)
        return false;
    item = i;
    return true;
}
}

// @decomp va=0x141052750 symbol=Miles_FindBucketItem_141052750 status=cleaned name=Miles_FindBucketItem subsys=audio_and_miles
extern "C" __declspec(noinline) bool Miles_FindBucketItem_141052750(Table* table, const unsigned __int64& key, int& index, int& item)
{
    return FindEntry(table, key, index, item);
}
