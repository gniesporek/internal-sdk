#pragma once

#include "../../../valve/structs/c_user_cmd.h"

class Miscellaneous {
public:
	static void Run(CUserCmd* pCommand);
	static void RunPrePrediction(CUserCmd* pCommand);
	static void RunPostPrediction(CUserCmd* pCommand);
	static void Paint();
private:
	static void BunnyHop(CUserCmd* pCommand);
	static void QuickStop(CUserCmd* pCommand);
};