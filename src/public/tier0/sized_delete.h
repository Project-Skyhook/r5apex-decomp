#pragma once
#include <stddef.h>

// The sized deallocation entry forwards to the engine allocator.
extern "C" void operator_delete_sized(void* block, size_t size);
