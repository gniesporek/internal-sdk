#include "../features.h"

#include "../../../valve/functions/hitbox_system.h"
#include "../../../valve/functions/trace_manager.h"

void Assistance::Run(CUserCmd* pCommand)
{
	if (!Interfaces::pEngineClient->IsInGame() || !Interfaces::pEngineClient->IsConnected())
		return;

	if (!Variables::Assistance::Enable)
		return;

	if (!Globals::LocalPlayerPawn->IsEntityAlive())
		return;

	PlayerInformation::pTargetEntity = nullptr;

	auto cachedEntities = Cache::GetEntitiesFromCache();
	if (cachedEntities.empty())
		return;

	PenetrationData penData = {};

	float best = FLT_MAX;
	Vector2D center(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2);

	// find target etc

	for (auto& entity : cachedEntities)
	{
		if (!entity.pPlayerController)
			continue;

		if (!entity.pPlayerController->GetPawnHandle().IsValid())
			continue;

		C_CSPlayerPawn* pPawn = (C_CSPlayerPawn*)(EntitySystem::GetEntityByHandle(entity.pPlayerController->GetPawnHandle()));
		if (!pPawn)
			continue;

		if (!pPawn->IsEntityPlayer())
			continue;

		if (!pPawn->IsEntityAlive())
			continue;

		if (pPawn == Globals::LocalPlayerPawn)
			continue;

		if (pPawn->GetTeamNum() == Globals::LocalPlayerPawn->GetTeamNum() && (!Interfaces::pConVar->GetConVar("mp_teammates_are_enemies") || !Interfaces::pConVar->GetConVar("mp_teammates_are_enemies")->value.i1))
			continue;

		Vector3D hitboxPosition = HitboxSystem::GetHitboxPosition(pPawn, HITBOX_HEAD);

		Vector2D screen;
		if (!Math::WorldToScreen(hitboxPosition, screen))
			continue;

		float distanceToCrosshair = screen.DistanceTo(center);

		if (distanceToCrosshair < best)
		{
			best = distanceToCrosshair;

			PlayerInformation::pTargetEntity = pPawn;
			PlayerInformation::TargetHitboxPosition = hitboxPosition;
		}
	}

	if (PlayerInformation::pTargetEntity)
	{
		Vector3D localEyePosition = Globals::PredictedEyePosition;
		Vector3D angle = Math::CalculateAngle(localEyePosition, PlayerInformation::TargetHitboxPosition);

		angle -= Globals::LocalPlayerPawn->GetPunchAngle();

		angle.Normalize();

		if (!Globals::ActiveWeapon)
			return;

		int weaponIndex = ((C_BaseEntity*)Globals::ActiveWeapon)->GetAttributeManager().GetEconItemView().GetDefinitionIndex();

		if (SeededHitChance(PlayerInformation::pTargetEntity, angle, Globals::ActiveWeapon, weaponIndex, pCommand)) {

			if (PenetrationSystem::SimulateFireBullet(localEyePosition, PlayerInformation::TargetHitboxPosition, PlayerInformation::pTargetEntity, Globals::ActiveWeapon, penData))
			{
				if (penData.Damage >= 101) // sanity check 
				{

					if (!Variables::Assistance::SilentAim)
					{
						Interfaces::pCSGOInput->SetViewAngles(angle);
					}

					pCommand->SetInputHistory(&angle, Globals::LocalPlayerController, PlayerInformation::pTargetEntity);

					if (Variables::Assistance::AutoShoot) {

						if (Globals::ActiveWeapon->CanFire())
						{
							pCommand->CSGOUserCmd.Attack1StartHistoryIndex = pCommand->CSGOUserCmd.InputHistoryEntry.nCurrentSize - 1;
							pCommand->CSGOUserCmd.SetBits(CSGOUSERCMD_BITS_ATTACK1_START_HISTORY_INDEX);
							pCommand->ButtonState.Value |= IN_ATTACK;

						}
					}
				}
			}
		}
	}

}

// this thing is detected use at your own risk works mainly on valves/community servers without nospread patch pushing this to base for lore
bool Assistance::SeededHitChance(C_CSPlayerPawn* target, Vector3D angle, C_CSWeapon* weapon, int weaponIndex, CUserCmd* cmd)
{
	int tick = Globals::LocalPlayerController->GetTickBase();

	weapon->UpdateAccuracy();

	float inaccuracy = weapon->GetInaccuracy();
	float spread = weapon->GetSpread();

	using GetRandomSeedFn = int(__thiscall*)(void*, Vector3D*, int);
	static GetRandomSeedFn GetRandomSeed = (GetRandomSeedFn)Utils::Memory::SignatureScan("client.dll", "48 89 5C 24 ? 57 48 81 EC ? ? ? ? F3 0F 10 0A");

	if (!GetRandomSeed)
		return false;

	int seed = GetRandomSeed(nullptr, &angle, tick);

	float range = weapon->GetWeaponData()->GetRange();

	Vector3D forward{}, right{}, up{};
	Math::AngleVectors(angle, &forward, &right, &up);

	Vector2D spreadVec = Math::PredictSpread(weaponIndex, weapon, seed + 1, inaccuracy, spread);

	Vector3D dir = forward + right * spreadVec.x + up * spreadVec.y;

	dir.Normalize();

	Vector3D start = Globals::PredictedEyePosition;
	Vector3D end = start + dir * range;

	CGameTrace trace;
	CRay ray;
	CTraceFilter filter{ Globals::LocalPlayerPawn, MASK_CLIP_TO_PLAYER, 3, 15 };

	TraceManager::InitGameTrace(&trace);
	TraceManager::ClipRayToEntity(&ray, start, end, target, &filter, &trace);

	return trace.Entity == target;
}