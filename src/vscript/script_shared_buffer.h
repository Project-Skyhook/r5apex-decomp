#pragma once
#include "tier0/platform.h"

namespace ScriptBinding
{
struct CUtlBufferLite
{
    u8* m_pMemory;        // +0x00
    s64 m_nCap;           // +0x08
    u64 m_pad10;          // +0x10
    volatile u64 m_get;            // +0x18
    s64 m_put;            // +0x20
    u8 m_error;           // +0x28
    u8 m_flags;           // +0x29
    u8 pad2A[0x06];
    s64 m_maxPut;         // +0x30
    s64 m_offset;         // +0x38
    u8 pad40[0x08];
    bool (*m_growFn)(CUtlBufferLite*, ptrdiff_t); // +0x48

    FORCEINLINE bool CheckPut(ptrdiff_t size)
    {
        if ((m_error & 1) || (m_flags & 8))
            return false;
        if (m_put < m_offset || m_nCap < m_put - m_offset + size)
        {
            if (!m_growFn(this, size))
            {
                m_error |= 1;
                return false;
            }
        }
        return true;
    }

    FORCEINLINE void Terminate(ptrdiff_t end)
    {
        if (end > m_maxPut)
        {
            if (!(m_flags & 8) && !(m_error & 1))
            {
                if (CheckPut(1))
                    m_pMemory[end - m_offset] = 0;
                else
                    m_error &= ~1;
            }
            m_maxPut = end;
        }
    }
};
}
