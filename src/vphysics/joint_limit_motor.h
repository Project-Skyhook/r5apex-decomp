#pragma once
#include "tier0/platform.h"

struct dxJointLimitMotor
{
    float m_flVelocity;
    float m_flMaxForce;
    float m_flLoStop;
    float m_flHiStop;
    float m_flFudgeFactor;
    float m_flNormalCFM;
    float m_flStopERP;
    float m_flStopCFM;
    float m_flBounce;
    int m_nLimit;
    float m_flLimitErr;
};
static_assert(sizeof(dxJointLimitMotor) == 0x2c, "Joint limit motor layout");

extern "C" int dxJointLimitMotor_testRotationalLimit(dxJointLimitMotor* motor, float angle);
