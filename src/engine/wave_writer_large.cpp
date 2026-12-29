// Source Engine: WriteWaveFile writes PCM RIFF/WAVE headers and sample payloads to disk.

#include "tier0/platform.h"
#include <stdio.h>

template<typename T>
static FORCEINLINE void WriteValue(FILE *file, T value)
{
    fwrite(&value, sizeof(value), 1, file);
}

// @decomp va=0x1402a5130 symbol=WriteWaveFile_1402A5130 status=cleaned name=WriteWaveFile subsys=engine_core
extern "C" DECOMP_NOINLINE bool WriteWaveFile_1402A5130(const char *path, const void *samples, int size, int bits, int channels, int rate)
{
    FILE *file = fopen(path, "wb");
    if (!file)
        return false;

    fwrite("RIFF", 4, 1, file);
    WriteValue<int>(file, 0);
    fwrite("WAVE", 4, 1, file);
    fwrite("fmt ", 4, 1, file);
    WriteValue<int>(file, 16);
    WriteValue<unsigned short>(file, 1);
    WriteValue<unsigned short>(file, channels);
    WriteValue<int>(file, rate);
    WriteValue<int>(file, rate * channels * (bits / 8));
    WriteValue<unsigned short>(file, channels * (bits / 8));
    WriteValue<unsigned short>(file, bits);
    fwrite("data", 4, 1, file);
    WriteValue<int>(file, size);
    fwrite(samples, size, 1, file);

    int length = ftell(file) - 8;
    fseek(file, 4, SEEK_SET);
    WriteValue<int>(file, length);
    fclose(file);
    return true;
}
