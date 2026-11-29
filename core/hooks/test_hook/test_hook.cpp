#include "../hooks.h"

bool __fastcall TestHook::hkTestHook(__int64 a1, __int64 a2)
{
	return oTestHook(a1, a2);
}
