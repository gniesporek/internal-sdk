#pragma once

enum class PredictionStage : int {
	CLIENT_COMMAND_TICK = 0,
	DEMO_PREENTITY,
	DEMO_SIMULATION,
	POSTNETUPDATE,
	SERVER_STARVED_AND_ADDED_USERCMD,
	CLIENT_FRAME_SIMULATE,
};

class Prediction {
public:
	static void RunClientPrediction(PredictionStage predictionStage);

	static void Start(CUserCmd* pCommand);
	static void End();

	class Info {
	public:
		static inline int PredictedFlags = 0;
		static inline float PredictedInaccuracy = 0.0f;
		static inline float PredictedSpread = 0.0f;
		static inline int PredictedTickBase = 0;
	};
};