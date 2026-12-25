#include "../features.h"

void AntiAim::Run(CUserCmd* pCommand)
{
	if (!Interfaces::pEngineClient->IsInGame() || !Interfaces::pEngineClient->IsConnected())
		return;

	if (!Globals::LocalPlayerPawn->IsEntityAlive())
		return;

	if (!Variables::AntiAim::Enable)
		return;

	if (!pCommand || !pCommand->CSGOUserCmd.BaseUserCmd || !pCommand->CSGOUserCmd.BaseUserCmd->ViewAngles)
		return;

	auto moveType = Globals::LocalPlayerPawn->GetMoveType();
	if (moveType == EMoveType::MOVETYPE_LADDER || moveType == EMoveType::MOVETYPE_NOCLIP)
		return;

	if (pCommand->ButtonState.Value & IN_USE)
		return;

	Vector3D newAngles = pCommand->CSGOUserCmd.BaseUserCmd->ViewAngles->Angle;

	newAngles.x = 89.f;
	newAngles.y += 180.f;
	while (newAngles.y > 180.f) newAngles.y -= 360.f;
	while (newAngles.y < -180.f) newAngles.y += 360.f;

	pCommand->CSGOUserCmd.BaseUserCmd->ViewAngles->Angle = newAngles;
	pCommand->CSGOUserCmd.BaseUserCmd->SetBits(BASE_BITS_VIEWANGLES);
}