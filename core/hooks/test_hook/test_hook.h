#pragma once

class TestHook
{
public:
	typedef bool(__fastcall* tTestHook)(__int64 a1, __int64 a2);
	static inline  tTestHook oTestHook = nullptr;
	static bool __fastcall hkTestHook(__int64 a1, __int64 a2);
};