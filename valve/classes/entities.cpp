#include "classes.h"

#include "../functions/trace_manager.h"

#include "../../core/ui/controls/variables.h"

#include "../../valve/structs/c_move_data.h"

bool C_BaseEntity::IsEntityPlayerController()
{
    if (FNV1A::Hash(this->GetSchemaClassBinding()->szName) == FNV1A::Hash("CCSPlayerController"))
        return true;

    return false;
}

bool C_BaseEntity::IsEntityPlayer()
{
    if (FNV1A::Hash(this->GetSchemaClassBinding()->szName) == FNV1A::Hash("C_CSPlayerPawn"))
        return true;

    return false;
}

bool C_BaseEntity::ComputeHitboxSurroundingBox(Vector3D* mins, Vector3D* maxs)
{
    // https://imgur.com/a/qQVFft7
    // char __fastcall ComputeHitboxSurroundingBox(__int64 a1, unsigned __int64 *a2, float *a3)

    typedef bool(__fastcall* fnComputeHitboxSurroundingBox)(C_BaseEntity*, Vector3D*, Vector3D*);
    static auto ComputeHitboxSurroundingBoxFn = (fnComputeHitboxSurroundingBox)(Utils::Memory::SignatureScan("client.dll", "48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 55 41 56 41 57 48 8D AC 24 ? ? ? ? B8 ? ? ? ? E8 ? ? ? ? 48 2B E0 48 8B FA"));
    return ComputeHitboxSurroundingBoxFn(this, mins, maxs);

}

bool C_BaseEntity::IsEntityAlive()
{
    return this->GetHealth() > 0;
}

Vector3D C_BaseEntity::GetEyePosition()
{
    return this->GetViewOffset() + this->GetSceneNode()->GetAbsOrigin();
}

Vector3D C_BaseEntity::GetShootPosition()
{
    struct ShootInfo {
        int tick;
        float fraction;
    };

    ShootInfo shootInfo{};
	shootInfo.tick = Globals::LocalPlayerController->GetTickBase();
	shootInfo.fraction = 0.f;
     
    typedef void* (__fastcall* fnCalcShootPos)(Vector3D*, C_BaseEntity*, ShootInfo*, void*, void*);
    static auto CalculateShootPosition = (fnCalcShootPos)Utils::Memory::SignatureScan("client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 56 57 41 56 48 83 EC ? 44 8B 92");


	Vector3D shootPos = Vector3D(0, 0, 0);
	CalculateShootPosition(&shootPos, this, &shootInfo, nullptr, nullptr);

	return shootPos; 
}

Vector3D C_BaseEntity::GetPunchAngle()
{
    // https://imgur.com/a/15Ork3y
	Vector3D punchAngle = Vector3D(0, 0, 0);
	typedef __int64(__fastcall* fnGetPunchAngle)(C_BaseEntity*, Vector3D*, bool);
    static auto GetPunchAngleFn = (fnGetPunchAngle)(Utils::Memory::SignatureScan("client.dll", "40 53 48 83 EC ? 48 8B 89 ? ? ? ? 48 8B DA E8"));
    GetPunchAngleFn(this, &punchAngle, true);
    return punchAngle;
}

C_BaseHandle C_BaseEntity::GetEntityHandle()
{
    // "xref" GetEntityHandle int *__fastcall sub_15E1B90(__int64 a1, int *a2)

    typedef int* (__fastcall* fnGetEntityHandle)(C_BaseEntity*, int*);
	static auto GetEntityHandleFn = (fnGetEntityHandle)(Utils::Memory::SignatureScan("client.dll", "4C 8B CA 48 85 C9"));
	if (!GetEntityHandleFn)
		return C_BaseHandle();

	int rawHandle = -1;
	GetEntityHandleFn(this, &rawHandle);

    return C_BaseHandle(rawHandle);
}

CSchemaClassBinding* CEntityInstance::GetSchemaClassBinding()
{
    /*
    __int64 __fastcall sub_150FFB0(__int64 a1, __int64 a2)
    {
            nullsub_1001();
            unknown_libname_427(a2, &unk_20D22D0);
            return a2;
        }
    */

    CSchemaClassBinding* pBinding = nullptr;
    Utils::Memory::CallVMT<void>(this, 47, &pBinding); // dynamic vmt because we can't use 1 signature for every entity instance at game (access violation)
    return pBinding;
}

void CPlayerMovementServices::SetPredictionData(CUserCmd* pCommand)
{
    typedef void(__thiscall* fnSetPredictionData)(CPlayerMovementServices*, CUserCmd*);
    static auto SetPredictionData = (fnSetPredictionData)(Utils::Memory::SignatureScan("client.dll", "48 89 5C 24 ? 57 48 83 EC ? 48 8B DA E8 ? ? ? ? 48 8B F8 48 85 C0 74"));
    SetPredictionData(this, pCommand);
}

void CPlayerMovementServices::ResetPredictionData()
{
    typedef void(__thiscall* fnResetPredictionData)(CPlayerMovementServices*);
    static auto ResetPredictionData = (fnResetPredictionData)(Utils::Memory::SignatureScan("client.dll", "48 83 EC ? B9 ? ? ? ? E8 ? ? ? ? 48 C7 05"));
    ResetPredictionData(this);
}

void CPlayerMovementServices::RunCommand(CUserCmd* pCommand)
{
	typedef void(__thiscall* fnRunCommand)(CPlayerMovementServices*, CUserCmd*);
	static auto RunCommand = (fnRunCommand)(Utils::Memory::SignatureScan("client.dll", "48 8B C4 48 81 EC ? ? ? ? 48 89 58 ? 48 89 68 ? 48 8B EA 48 89 70 ? 48 8B F1"));
	RunCommand(this, pCommand);
}

void CPlayerMovementServices::SetupMove(CUserCmd* pCmd, CMoveData* pMoveData)
{
    // dev_create_move_report
    typedef void(__fastcall* fnSetupMove)(CPlayerMovementServices*, CUserCmd*, CMoveData*);
    static auto SetupMove = (fnSetupMove)(Utils::Memory::SignatureScan("client.dll", "40 53 56 48 83 EC ? 48 89 6C 24 ? 49 8B F0"));
    SetupMove(this, pCmd, pMoveData);
}

void CPlayerMovementServices::ProcessMovement(CMoveData* pMoveData)
{
    // #STR: "forward %f\n", "pa start %f", "pa end %f", "end %f %f %f", "following entity %d", "start %f %f %f"
    typedef void(__fastcall* fnProcessMovement)(CPlayerMovementServices*, CMoveData*);
    static auto ProcessMovement = (fnProcessMovement)(Utils::Memory::SignatureScan("client.dll", "40 57 41 57 48 81 EC ? ? ? ? 48 83 79"));
    ProcessMovement(this, pMoveData);
}

void CPlayerMovementServices::FinishMove(CUserCmd* pCmd, CMoveData* pMoveData)
{
    // sv_subtick_movement_view_angles, below the func
    typedef void(__fastcall* fnFinishMove)(CPlayerMovementServices*, CUserCmd*, CMoveData*);
    static auto FinishMove = (fnFinishMove)(Utils::Memory::SignatureScan("client.dll", "40 55 53 57 41 56 48 8D 6C 24 ? 48 81 EC ? ? ? ? 44 0F 29 44 24"));
    FinishMove(this, pCmd, pMoveData);
}

CCSWeaponBaseVData* C_CSWeapon::GetWeaponData()
{
    static const auto offset = *(uint32_t*)(Utils::Memory::SignatureScan("client.dll", "48 8B 81 ? ? ? ? 48 8B 88 ? ? ? ? 48 8D 05") + 3);
    return *(CCSWeaponBaseVData**)(std::uintptr_t(this) + offset);
}

void C_CSWeapon::UpdateAccuracy()
{
    typedef void(__thiscall* fnUpdateAccuracyPenalty)(C_CSWeapon*);
    static auto UpdateAccuracyPenalty = (fnUpdateAccuracyPenalty)(Utils::Memory::SignatureScan("client.dll", "40 57 41 56 48 83 EC ? 48 8B F9"));
    UpdateAccuracyPenalty(this);
}

float C_CSWeapon::GetInaccuracy()
{
    float a1, a2;
    typedef float(__thiscall* fnGetInaccuarcy)(C_CSWeapon*, float*, float*);
    static auto GetInaccuracy = (fnGetInaccuarcy)(Utils::Memory::SignatureScan("client.dll", "48 89 5C 24 ? 55 56 57 48 81 EC ? ? ? ? 44 0F 29 84 24"));
    return GetInaccuracy(this, &a1, &a2);
}

float C_CSWeapon::GetSpread()
{
    typedef float(__thiscall* fnGetSpread)(C_CSWeapon*);
    static auto GetSpread = (fnGetSpread)(Utils::Memory::SignatureScan("client.dll", "48 63 91 ? ? ? ? 48 8B 81 ? ? ? ? 85 D2 78 ? 48 83 FA ? 73 ? F3 0F 10 84 90 ? ? ? ? C3 F3 0F 10 80 ? ? ? ? C3 CC CC CC CC CC 40 53"));
    return GetSpread(this);
}

bool C_CSWeapon::CanFire()
{
    CCSWeaponBaseVData* weaponInfo = this->GetWeaponData();
    if (!weaponInfo)
        return false;

    bool IsWeaponReloading = this->IsReloading() && !weaponInfo->IsReloadingSingle();
    if (IsWeaponReloading)
        return false;

    if (this->GetClip() <= 0)
        return false;

    float serverTime = Globals::LocalPlayerController->GetTickBase() * 0.015625f;

    float nextAttack = this->GetNextPrimaryAttackTick() * 0.015625f;
    return serverTime >= nextAttack;
}

bool CPlayer_ItemServices::HasPlayerArmor(int hitGroup)
{
    switch (hitGroup)
    {
    case HITGROUP_HEAD:
        return this->HasHelmet();
        break;
    case HITGROUP_GENERIC:
    case HITGROUP_CHEST:
    case HITGROUP_STOMACH:
    case HITGROUP_LEFTARM:
    case HITGROUP_RIGHTARM:
        return Globals::LocalPlayerPawn->GetArmor() > 0.f;
        break;
    default:
        return false;
    }
}

CCStrike15ItemDefinition* C_EconItemView::GetEconItemSystem()
{
    typedef CCStrike15ItemDefinition* (__fastcall* fnGetEconItemSystem)(C_EconItemView* item);
    static auto pGetEconItemSystem = (fnGetEconItemSystem)(Utils::Memory::RelativeAddress(Utils::Memory::SignatureScan("client.dll", "E8 ? ? ? ? 48 8B 88 ? ? ? ? 48 85 C9 74 ? 4C 8B 01"), 1, 5));
    
    if (!pGetEconItemSystem)
        return nullptr;

    return pGetEconItemSystem(this);
}
