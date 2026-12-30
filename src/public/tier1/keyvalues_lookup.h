#pragma once

#include "tier0/platform.h"

namespace KeyValueTree
{
struct Key;
}

extern "C" KeyValueTree::Key* FindKey_1404744E0(KeyValueTree::Key* key, const char* name, bool create);

namespace KeyValueTree
{
// Return the node through the caller's KeyValues layout.
template<class T = void>
static FORCEINLINE T* FindKey(void* key, const char* name, bool create)
{
    return reinterpret_cast<T*>(FindKey_1404744E0(static_cast<Key*>(key), name, create));
}
}
