#pragma once

#include "tier0/platform.h"

namespace RecordImage
{
struct Job { char data[0x88]; };
struct Value { char data[0x10]; };
struct Record
{
    Value key;
    Value value;
    Job* job;
    Record* left;
    Record* right;
    Record* next;
};

static_assert(sizeof(Record) == 0x40, "Serialized record size");
} // namespace RecordImage

extern "C" void WriteRecord_14104F420(RecordImage::Record*, char*, char**, int);
