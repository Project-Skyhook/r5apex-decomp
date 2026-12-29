// materialsystem: wide-string buffer release helper.
#include "tier0/platform.h"

namespace RenStringW3L {

struct WString {
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    size_t size; // 0x10
    size_t res;  // 0x18
};

extern "C" {
void __fastcall EngineString_Free_14117FCF0_w3l(void* ptr, size_t bytes);
__declspec(noreturn) void __cdecl EngineString_InvalidParameter_1411BABF4_w3l();
}

} // namespace RenStringW3L

using namespace RenStringW3L;

// @decomp va=0x140402ec0 size=97 status=cleaned symbol=WString_Tidy_w3l
extern "C" DECOMP_NOINLINE void WString_Tidy_w3l(WString* self) {
    size_t res = self->res;
    if (res >= 8) {
        void* p = self->ptr;
        size_t bytes = res * 2 + 2;
        if (bytes >= 0x1000) {
            bytes += 0x27;
            void* raw = *(reinterpret_cast<void**>(p) - 1);
            size_t off = reinterpret_cast<uintptr_t>(p) - reinterpret_cast<uintptr_t>(raw);
            if (off < 8 || off > 39) {
                EngineString_InvalidParameter_1411BABF4_w3l();
            }
            p = raw;
        }
        EngineString_Free_14117FCF0_w3l(p, bytes);
    }
    self->res = 7;
    self->size = 0;
    self->buf[0] = 0;
}
