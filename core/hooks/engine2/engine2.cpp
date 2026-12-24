#include "../hooks.h"

#include "../../renderer/drawing.h"

void __fastcall OnClientOutput::hkOnClientOutput(__int64 a1, __int64 a2)
{
	if (Renderer::m_bInitialized)
	{
		RenderStackSystem::ClearDrawData();

		RenderStackSystem::Text::Shadow(ImGui::GetFont(), Vector2D(10, 10), "welcome", Colors::White(), Colors::Black(180), 1.f, false);

		Visuals::Paint();

		Miscellaneous::Paint();

		RenderStackSystem::SwapDrawData();
	}

	oOnClientOutput(a1, a2);
}

void __fastcall NetworkGameClientWrapper::hkNetworkGameClientWrapper(__int64 a1)
{
	NetworkGameClientWrapper::pNetworkGameClientWrapper = (void*)a1;

	oNetworkGameClientWrapper(a1);
}
