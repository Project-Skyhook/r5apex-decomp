#pragma once

struct RateTimer {
    double m_interval;             // 0x00
    volatile long long m_lastTick; // 0x08

    __declspec(noinline) bool TryAcquire();
};
