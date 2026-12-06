#include "../hooks.h"

#include "../../../valve/structs/c_user_cmd.h"

void CreateMove::hkCreateMove(CCSGOInput* a1, int a2, char a3)
{
	Prediction::RunClientPrediction(PredictionStage::CLIENT_COMMAND_TICK);

	oCreateMove(a1, a2, a3);

	Globals::LocalPlayerPawn = C_CSPlayerPawn::GetLocalPlayer();
	if (!Globals::LocalPlayerPawn)
		return;

	Globals::LocalPlayerController = CCSPlayerController::GetLocalPlayer();
	if (!Globals::LocalPlayerController)
		return;

	if (Globals::LocalPlayerPawn && Globals::LocalPlayerPawn->IsEntityAlive()) {
		if (Globals::LocalPlayerPawn->GetWeaponServices()) {

			Globals::ActiveWeapon = (C_CSWeapon*)EntitySystem::GetEntityByHandle(Globals::LocalPlayerPawn->GetWeaponServices()->GetWeaponHandle());
			Globals::PredictedEyePosition = Globals::LocalPlayerPawn->GetShootPosition();
		
		}
	}

	CUserCmd* pUserCmd = CUserCmd::GetUserCmd(Globals::LocalPlayerController);
	if (!pUserCmd || !pUserCmd->CSGOUserCmd.BaseUserCmd || !pUserCmd->CSGOUserCmd.BaseUserCmd->ViewAngles)
		return;

	Prediction::Start();

	Assistance::Run(pUserCmd);
	Miscellaneous::Run(pUserCmd);

	Prediction::End();

}
