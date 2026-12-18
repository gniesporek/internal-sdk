#pragma once

#include "../vectors/vectors.h"
#include "../../valve/functions/trace_manager.h"

#include "../structs/c_user_cmd.h"

class CTouchlist
{
public:
    Vector3D  deltaVelocity;
    CGameTrace trace;
};


#pragma pack(push, 1)
class CMoveData
{
public:
    CMoveData() = default;

    uint8_t m_nFlags; // 0x0
    char pad_232[0x3];

    uint32_t m_nPlayerHandle; // 0x4
    Vector3D m_vecAbsViewAngles; // 0x8
    Vector3D m_vecViewAngles; // 0x14
    Vector3D m_vecLastMovementImpulses; // 0x20

    float m_flForwardMove; // 0x2C
    float m_flSideMove; // 0x30
    float m_flUpMove; // 0x34

    Vector3D m_vecVelocity; // 0x38
    Vector3D m_vecAngles; // 0x44

    char pad_241[0x10];
  
    CUtlVector<CSubtickMoveStep> m_SubTickMoves; // 0x60
    CUtlVector<CSubtickMoveStep> m_AttackSubTickMoves; // 0x78

    float m_flUnknown90; // 0x90

    char pad_66[0x4];

    CUtlVector<CTouchlist> m_TouchList; // 0x98

    Vector3D m_vecCollisionNormal; // 0xB0
    Vector3D m_vecGroundNormal; // 0xBC
    Vector3D m_vecAbsOrigin; // 0xC8

    int32_t m_nFullMoveStartTick; // 0xD4
    int32_t m_nFullMoveEndTick; // 0xD8

    float m_flFullMoveStartFraction; // 0xDC
    float m_flFullMoveEndFraction; // 0xE0

    char pad_80[0x4];

    Vector3D m_outWishVel; // 0xE8
    Vector3D m_vecOldAngles; // 0xF4

    Vector2D m_vecWalkWishVel; // 0x100
    Vector3D m_vecContinuousAcceleration; // 0x108
    Vector3D m_vecFrameVelocityDelta; // 0x114

    float m_flMaxSpeed; // 0x120
    float m_flClientMaxSpeed; // 0x124
    float m_flExcessFrictionDrop; // 0x128

    float m_flPreAirMovePosZ; // 0x12C
    float m_flPreAirMoveVelZ; // 0x130
    float m_flPreAirMoveAccelZ; // 0x134

    bool m_bInAir; // 0x138
    bool m_bGameCodeMovedPlayer; // 0x139
    bool m_bUseFrictionStashedSpeed; // 0x13A;

    char pad_89[0x5];
};

#pragma pack(pop)

static_assert(sizeof(CMoveData) == 0x140);
static_assert(offsetof(CMoveData, m_flUnknown90) == 0x90);
static_assert(offsetof(CMoveData, m_TouchList) == 0x98);
static_assert(offsetof(CMoveData, m_vecWalkWishVel) == 0x100);
static_assert(offsetof(CMoveData, m_bInAir) == 0x138);