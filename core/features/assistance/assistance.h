#pragma once

#include "../../../valve/structs/c_user_cmd.h"

class Assistance {
public:
	static void Run(CUserCmd* pCommand);
	
	static inline C_CSPlayerPawn* GetTargetEntity() { return PlayerInformation::pTargetEntity; }

private:
	struct PlayerInformation {
		static inline C_CSPlayerPawn* pTargetEntity = nullptr;
		static inline Vector3D TargetHitboxPosition = Vector3D(0, 0, 0);
	};

	struct SpreadInformation
	{
		static inline int Seed = 0;
		static inline Vector3D Angle = Vector3D(0, 0, 0);
		static inline bool Found = false;
	};

	static bool SeededHitChance(C_CSPlayerPawn* target, Vector3D angle, C_CSWeapon* weapon, int weaponIndex, CUserCmd* cmd);
	static SpreadInformation NoSpread(C_CSWeapon* weapon, Vector3D angle, int weaponIndex, CUserCmd* cmd);
	static bool HitChance(C_CSPlayerPawn* target, Vector3D angle, C_CSWeapon* weapon);

	static void AutoStop(CUserCmd* pCmd);

};