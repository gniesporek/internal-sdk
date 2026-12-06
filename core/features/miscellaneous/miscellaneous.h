#pragma once

#include "../../../valve/structs/c_user_cmd.h"

class Miscellaneous {
public:
	static void Run(CUserCmd* pCommand);
private:
	static void BunnyHop(CUserCmd* pCommand);
};