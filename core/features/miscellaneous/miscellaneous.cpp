#include "../features.h"

void Miscellaneous::Run(CUserCmd* pCommand)
{
	if (!Interfaces::pEngineClient->IsInGame() || !Interfaces::pEngineClient->IsConnected())
		return;

	if (!Globals::LocalPlayerPawn->IsEntityAlive())
		return;

	BunnyHop(pCommand);
	QuickStop(pCommand);
}

void Miscellaneous::RunPrePrediction(CUserCmd* pCommand)
{
	if (!Interfaces::pEngineClient->IsInGame() || !Interfaces::pEngineClient->IsConnected())
		return;

	if (!Globals::LocalPlayerPawn->IsEntityAlive())
		return;

	AntiAim(pCommand);
}

void Miscellaneous::RunPostPrediction(CUserCmd* pCommand)
{
	if (!Interfaces::pEngineClient->IsInGame() || !Interfaces::pEngineClient->IsConnected())
		return;

	if (!Globals::LocalPlayerPawn->IsEntityAlive())
		return;

}

// simple as hell bhop not perfect at all
void Miscellaneous::BunnyHop(CUserCmd* pCommand)
{
	if (!Variables::Miscellaneous::BunnyHop)
		return;
	
	RepeatedPtrField_t<CSubtickMoveStep>& subtickMoves = pCommand->CSGOUserCmd.BaseUserCmd->SubtickMoves;
	if (Globals::LocalPlayerPawn->GetMoveType() == EMoveType::MOVETYPE_LADDER)
		return;

	auto flags = Prediction::Info::PredictedFlags;

	if (!(flags & FL_ONGROUND))
	{
		pCommand->ButtonState.Value &= ~ECommandButtons::IN_JUMP;
		pCommand->ButtonState.ValueChanged &= ~ECommandButtons::IN_JUMP;
		pCommand->ButtonState.ValueScroll &= ~ECommandButtons::IN_JUMP;

		for (int i = 0; i < subtickMoves.nCurrentSize; i++)
		{
			CSubtickMoveStep* subtickMoveStep = subtickMoves.pRep->tElements[i];
			if (!subtickMoveStep)
				continue;

			if (subtickMoveStep->Buttons & ECommandButtons::IN_JUMP)
			{
				subtickMoveStep->Pressed = false;
			}
		}
	}
}

void Miscellaneous::QuickStop(CUserCmd* pCommand)
{

	if (!Variables::Miscellaneous::FastStop)
		return;

	if (pCommand->ButtonState.Value & IN_JUMP)
		return;

	if (!(Prediction::Info::PredictedFlags & FL_ONGROUND))
		return;

	if (pCommand->ButtonState.Value & (IN_FORWARD | IN_BACK | IN_MOVELEFT | IN_MOVERIGHT))
		return;

	Vector3D velocity = Globals::LocalPlayerPawn->GetAbsVelocity();
	float speed = velocity.Length2D();

	if (speed < 15.0f)
		return;

	Vector3D direction = Math::ToAngles(velocity); 

	float viewYaw = Interfaces::pCSGOInput->GetViewAngles()->y;
	direction.y -= viewYaw;

	Vector3D forward;
	Math::AngleVectors(direction, forward);

	Vector3D finalDir = forward * -speed;

	finalDir.x = std::clamp(finalDir.x, -1.0f, 1.0f);
	finalDir.y = std::clamp(finalDir.y, -1.0f, 1.0f);

	pCommand->CSGOUserCmd.BaseUserCmd->ForwardMove = finalDir.x;
	pCommand->CSGOUserCmd.BaseUserCmd->SetBits(BASE_BITS_FORWARDMOVE);

	pCommand->CSGOUserCmd.BaseUserCmd->SideMove = finalDir.y;
	pCommand->CSGOUserCmd.BaseUserCmd->SetBits(BASE_BITS_LEFTMOVE);
}

void Miscellaneous::AntiAim(CUserCmd* pCommand)
{
	if (!Variables::Miscellaneous::AntiAim)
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


void Miscellaneous::Paint()
{
	if (!Interfaces::pEngineClient->IsInGame() || !Interfaces::pEngineClient->IsConnected())
		return;

	if (Variables::Miscellaneous::AntiAim) // anti aim indicators
	{
	
		
	}
}