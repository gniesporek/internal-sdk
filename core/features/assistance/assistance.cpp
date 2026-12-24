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

	Miscellaneous::AntiAimInfo::Fired = false;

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

		int weaponIndex = ((C_BaseEntity*)Globals::ActiveWeapon)->GetAttributeManager().GetEconItemView().GetDefinitionIndex();

		if (PenetrationSystem::SimulateFireBullet(localEyePosition, PlayerInformation::TargetHitboxPosition, PlayerInformation::pTargetEntity, Globals::ActiveWeapon, penData))
		{
			if (penData.Damage >= 101) // sanity check 
			{
				if (!Globals::ActiveWeapon->CanFire())
					return;

				AutoStop(pCommand);

				if (HitChance(PlayerInformation::pTargetEntity, angle, Globals::ActiveWeapon))
				{
					if (!Variables::Assistance::SilentAim)
					{
						Interfaces::pCSGOInput->SetViewAngles(angle);
					}

					pCommand->CSGOUserCmd.BaseUserCmd->ViewAngles->Angle.x = 179;

					pCommand->SetInputHistory(&angle, Globals::LocalPlayerController, PlayerInformation::pTargetEntity);

					if (Variables::Assistance::AutoShoot) {

						pCommand->CSGOUserCmd.Attack1StartHistoryIndex = pCommand->CSGOUserCmd.InputHistoryEntry.nCurrentSize - 1;
						pCommand->CSGOUserCmd.SetBits(CSGOUSERCMD_BITS_ATTACK1_START_HISTORY_INDEX);
						pCommand->ButtonState.Value |= IN_ATTACK;

					}
				}

				// seeded / nospread ready to implement here
			}
		}
	}
}

// this thing is detected use at your own risk works mainly on valves/community servers without nospread patch pushing this to base for lore
bool Assistance::SeededHitChance(C_CSPlayerPawn* target, Vector3D angle, C_CSWeapon* weapon, int weaponIndex, CUserCmd* cmd)
{
	if (Interfaces::pConVar->GetConVar("weapon_accuracy_nospread")->value.i1)
		return true;

	int tick = Globals::LocalPlayerController->GetTickBase();

	weapon->UpdateAccuracy();

	float inaccuracy = Prediction::Info::PredictedInaccuracy;
	float spread = Prediction::Info::PredictedSpread;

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

	// check if we hit our hitbox with trace
	if (trace.Hitbox->HitboxIndex != HITBOX_HEAD)
		return false;

	return trace.Entity == target;
}

// roll no spread works fine
Assistance::SpreadInformation Assistance::NoSpread(C_CSWeapon* weapon, Vector3D angle, int weaponIndex, CUserCmd* cmd)
{
	SpreadInformation spreadInfo{};

	if (Interfaces::pConVar->GetConVar("weapon_accuracy_nospread")->value.i1)
		return spreadInfo;

	if (!Variables::Assistance::AutoShoot && !Variables::Assistance::SilentAim)
		return spreadInfo;

	int tick = Globals::LocalPlayerController->GetTickBase();

	weapon->UpdateAccuracy();

	float inaccuracy = Prediction::Info::PredictedInaccuracy;
	float spread = Prediction::Info::PredictedSpread;

	using GetRandomSeedFn = int(__thiscall*)(void*, Vector3D*, int);
	static GetRandomSeedFn GetRandomSeed = (GetRandomSeedFn)Utils::Memory::SignatureScan("client.dll", "48 89 5C 24 ? 57 48 81 EC ? ? ? ? F3 0F 10 0A");

	if (!GetRandomSeed)
		return spreadInfo;

	for (float pitch = 0.f; pitch < 360.f; pitch += 0.5f)
	{
		Vector3D testAngle(pitch, angle.y, 0.f);

		int seed = GetRandomSeed(nullptr, &testAngle, tick);

		Vector2D spreadVec = Math::PredictSpread(weaponIndex, weapon, seed + 1, inaccuracy, spread);

		Vector3D corrected = angle;

		float spreadLenght = sqrt(spreadVec.x * spreadVec.x + spreadVec.y * spreadVec.y);

		corrected.x += Math::RAD2DEG(atan(spreadLenght));
		corrected.z = -Math::RAD2DEG(atan2(spreadVec.x, spreadVec.y));

		if (GetRandomSeed(nullptr, &corrected, tick) == seed)
		{
			spreadInfo.Seed = seed;
			spreadInfo.Angle = corrected;
			spreadInfo.Found = true;
			return spreadInfo;
		}
	}

	return spreadInfo;
}

bool Assistance::HitChance(C_CSPlayerPawn* Target, Vector3D bestAngle, C_CSWeapon* weapon)
{
	if (Interfaces::pConVar->GetConVar("weapon_accuracy_nospread")->value.i1)
		return true;

	weapon->UpdateAccuracy();

	Vector3D localPos = Globals::PredictedEyePosition;

	const int MAX_SEED = 255;

	Vector3D forward{}, right{}, up{};
	Math::AngleVectors(bestAngle, &forward, &right, &up);

	int TotalHits = 0;
	int NeededHits = (int)std::ceil((Variables::Assistance::HitchanceValue / 100.f) * MAX_SEED);

	float WeaponSpread = Prediction::Info::PredictedSpread;
	float WeaponInaccuracy = Prediction::Info::PredictedInaccuracy;
	float Range = weapon->GetWeaponData()->GetRange();

	CTraceFilter filter{ Globals::LocalPlayerPawn, MASK_CLIP_TO_PLAYER, 3, 15 };

	for (int SEED = 0; SEED < MAX_SEED; SEED++)
	{
		Vector3D SpreadVector = Math::CalculateSpread(SEED, WeaponInaccuracy, WeaponSpread);

		Vector3D Direction = forward + right * -SpreadVector.x + up * SpreadVector.y;
		Direction.Normalize();

		Vector3D EndPosition = localPos + Direction * Range;

		CRay ray;
		CGameTrace trace;
		TraceManager::InitGameTrace(&trace);
		TraceManager::ClipRayToEntity(&ray, localPos, EndPosition, Target, &filter, &trace);

		if (trace.Entity)
			TotalHits++;

		if (TotalHits + (MAX_SEED - SEED) < NeededHits)
			return false;

		if (TotalHits >= NeededHits)
			return true;
	}

	return false;
}

void Assistance::AutoStop(CUserCmd* pCmd)
{
	if (!Variables::Assistance::AutoStop)
		return;

	if (!(Prediction::Info::PredictedFlags & FL_ONGROUND))
		return;

	Vector3D velocity = Globals::LocalPlayerPawn->GetAbsVelocity();
	float speed = velocity.Length2D();

	if (speed < 15.0f)
		return;

	float viewYaw = Interfaces::pCSGOInput->GetViewAngles()->y;
	float velYaw = atan2f(velocity.y, velocity.x) * (180.f / M_PI);

	float delta = velYaw - viewYaw;

	while (delta > 180.f) delta -= 360.f;
	while (delta < -180.f) delta += 360.f;

	float rad = delta * (M_PI / 180.f);

	float forward = std::clamp(-cosf(rad), -1.f, 1.f);
	float side = std::clamp(-sinf(rad), -1.f, 1.f);

	pCmd->CSGOUserCmd.BaseUserCmd->ForwardMove = forward;
	pCmd->CSGOUserCmd.BaseUserCmd->SetBits(BASE_BITS_FORWARDMOVE);

	pCmd->CSGOUserCmd.BaseUserCmd->SideMove = side;
	pCmd->CSGOUserCmd.BaseUserCmd->SetBits(BASE_BITS_LEFTMOVE);
}
