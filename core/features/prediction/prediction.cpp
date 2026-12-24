#include "../features.h"

void Prediction::RunClientPrediction(PredictionStage predictionStage)
{
	typedef void(__fastcall* fnClientSidePrediction)(void*, PredictionStage);
	static auto ClientSidePrediction = (fnClientSidePrediction)(Utils::Memory::SignatureScan("engine2.dll", "40 55 41 56 48 83 EC ? 80 B9"));
	if (!ClientSidePrediction)
		return;

	if (!NetworkGameClientWrapper::pNetworkGameClientWrapper)
		return;

	ClientSidePrediction(NetworkGameClientWrapper::pNetworkGameClientWrapper, predictionStage);
}

void Prediction::Start(CUserCmd* pCommand)
{

	if (!Interfaces::pEngineClient->IsConnected() || !Interfaces::pEngineClient->IsInGame())
		return;

	if (!Globals::LocalPlayerPawn->IsEntityAlive())
		return;

	CPlayerMovementServices* moveServices = Globals::LocalPlayerPawn->GetMovementServices();
	if (!moveServices)
		return;

	CPlayer_WeaponServices* weaponServices = Globals::LocalPlayerPawn->GetWeaponServices();
	if (!weaponServices)
		return;

	Globals::ActiveWeapon = nullptr; // reset

	Globals::ActiveWeapon = (C_CSWeapon*)EntitySystem::GetEntityByHandle(weaponServices->GetWeaponHandle());

	if (!Globals::ActiveWeapon)
		return;

	moveServices->SetPredictionData(pCommand);

	Globals::ActiveWeapon->UpdateAccuracy();

	Prediction::Info::PredictedTickBase = Globals::LocalPlayerController->GetTickBase();

	Prediction::Info::PredictedFlags = Globals::LocalPlayerPawn->GetFlags();
	Prediction::Info::PredictedInaccuracy = Globals::ActiveWeapon->GetInaccuracy();
	Prediction::Info::PredictedSpread = Globals::ActiveWeapon->GetSpread();

	Globals::PredictedEyePosition = Globals::LocalPlayerPawn->GetShootPosition();

	Globals::LocalPlayerController->RunPhysicsThink();
}

void Prediction::End()
{
	if (!Interfaces::pEngineClient->IsConnected() || !Interfaces::pEngineClient->IsInGame())
		return;

	if (!Globals::LocalPlayerPawn->IsEntityAlive())
		return;

	// restore our predicted info
	CPlayerMovementServices* moveServices = Globals::LocalPlayerPawn->GetMovementServices();
	if (!moveServices)
		return;

	moveServices->ResetPredictionData();
}
