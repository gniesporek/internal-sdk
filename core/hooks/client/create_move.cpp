#include "../hooks.h"

#include "../../../valve/structs/c_user_cmd.h"

void CreateMove::hkCreateMove(CCSGOInput* a1, int a2, char a3)
{
	Prediction::RunClientPrediction(PredictionStage::CLIENT_COMMAND_TICK);

	oCreateMove(a1, a2, a3);

	Cache::PreUpdate(); // call 1 time

	Globals::LocalPlayerPawn = C_CSPlayerPawn::GetLocalPlayer();
	Globals::LocalPlayerController = CCSPlayerController::GetLocalPlayer();

	if (!Globals::LocalPlayerPawn || !Globals::LocalPlayerController)
		return;

	CUserCmd* pUserCmd = CUserCmd::GetUserCmd(Globals::LocalPlayerController);
	if (!pUserCmd || !pUserCmd->CSGOUserCmd.BaseUserCmd || !pUserCmd->CSGOUserCmd.BaseUserCmd->ViewAngles)
		return;

	Vector3D oldAngles = Globals::CameraViewAngles;

	Miscellaneous::RunPrePrediction(pUserCmd);

	Prediction::Start(pUserCmd);

	Assistance::Run(pUserCmd);

	Miscellaneous::Run(pUserCmd);

	Prediction::End();

	Math::MovementCorrection(pUserCmd, oldAngles.y, pUserCmd->CSGOUserCmd.BaseUserCmd->ViewAngles->Angle.y);
}
