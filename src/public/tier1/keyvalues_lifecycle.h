#pragma once

namespace KeyValuePair
{
struct Key;
}

namespace KeyValueStorage
{
struct Key;
}

extern "C" KeyValuePair::Key* InitKeyValueString_140472DC0(
    KeyValuePair::Key* key, const char* name, const char* field, const char* value);
extern "C" void SetString_140474FD0(KeyValueStorage::Key* key, const char* value);
extern "C" void DestroyKeyValues_140473210(KeyValueStorage::Key* key);
