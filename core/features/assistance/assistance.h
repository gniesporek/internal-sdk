#pragma once

#include "../../../valve/structs/c_user_cmd.h"

class Assistance {
public:
	static void Run(CUserCmd* pCommand);
	static bool SeededHitChance(C_CSPlayerPawn* target, Vector3D angle, C_CSWeapon* weapon, int weaponIndex, CUserCmd* cmd);

	static inline C_CSPlayerPawn* GetTargetEntity() { return PlayerInformation::pTargetEntity; }
private:
	struct PlayerInformation {
	public:
		static inline C_CSPlayerPawn* pTargetEntity = nullptr;
		static inline Vector3D TargetHitboxPosition = Vector3D(0, 0, 0);
	};

};