#include "../features.h"

void Miscellaneous::Run(CUserCmd* pCommand)
{
	if (!Interfaces::pEngineClient->IsInGame() || !Interfaces::pEngineClient->IsConnected())
		return;

	if (!Globals::LocalPlayerPawn->IsEntityAlive())
		return;

	BunnyHop(pCommand);

}

// simple as hell bhop not perfect at all
void Miscellaneous::BunnyHop(CUserCmd* pCommand)
{
	if (!Variables::Miscellaneous::BunnyHop)
		return;
	
	RepeatedPtrField_t<CSubtickMoveStep>& subtickMoves = pCommand->CSGOUserCmd.BaseUserCmd->SubtickMoves;
	if (subtickMoves.nCurrentSize == 0)
		return;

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
	
