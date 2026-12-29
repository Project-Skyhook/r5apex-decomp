// Squirrel VM: appends integer and entry items.
#include "tier0/platform.h"

extern "C" void* SQ_Realloc(void*, u32, u32, s32);

namespace
{
template<class T>
struct SQVector
{
    s32 context;
    T* values;
    u32 count, capacity;

    FORCEINLINE T* append(const T& value)
    {
        if (capacity <= count)
        {
            u32 size = count * 2;
            size = size ? size : 4;
            values = static_cast<T*>(SQ_Realloc(values, capacity * sizeof(T), size * sizeof(T), context));
            capacity = size;
        }
        T* slot = &values[count++];
        *slot = value;
        return slot;
    }
};

struct Entry { void* fields[3]; };
}

// @decomp va=0x141083240 symbol=SQAppendInt status=cleaned name=SQAppendInt subsys=squirrel_vm
extern "C" int* SQAppendInt(SQVector<int>* list, const int& value)
{
    return list->append(value);
}

// @decomp va=0x1410a2990 symbol=SQAppendEntry status=cleaned name=SQAppendEntry subsys=squirrel_vm
extern "C" Entry* SQAppendEntry(SQVector<Entry>* list, const Entry& value)
{
    return list->append(value);
}

