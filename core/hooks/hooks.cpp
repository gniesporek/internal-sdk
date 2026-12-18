#include "hooks.h"

bool HooksManager::Setup()
{
    if (MH_Initialize() != MH_OK) {
        MESSAGE_ERROR("failed to initialize minhook");
        return false;
    }
    
    Interfaces::pConVar->Setup();

    CreateHook("PresentScene", "gameoverlayRenderer64.dll", "48 89 5C 24 ? 48 89 6C 24 ? 56 57 41 54 41 56 41 57 48 83 EC ? 41 8B E8", false, &PresentScene::oPresentScene, PresentScene::hkPresentScene);
    CreateHook("CreateSwapChain", "gameoverlayRenderer64.dll", "40 53 55 56 57 48 83 EC ? 48 8B F9 49 8B F1 48 8D 0D ? ? ? ? 49 8B D8 48 8B EA E8 ? ? ? ? 48 8D 0D ? ? ? ? E8 ? ? ? ? 48 8D 0D ? ? ? ? E8 ? ? ? ? 48 8D 0D ? ? ? ? E8 ? ? ? ? 48 8B 05 ? ? ? ? 4C 8B CE 4C 8B C3 48 8B D5 48 8B CF FF D0 8B D8 85 C0 78 ? 48 85 F6 74 ? 48 83 3E ? 74 ? 48 8B D5 48 8B CE E8 ? ? ? ? 8B C3 48 83 C4 ? 5F 5E 5D 5B C3 CC CC CC CC CC CC CC CC CC CC CC CC CC CC CC 48 89 5C 24", false, &CreateSwapChain::oCreateSwapChain, CreateSwapChain::hkCreateSwapChain);
    CreateHook("ResizeBuffers", "gameoverlayRenderer64.dll", "40 53 55 56 57 41 54 41 56 41 57 48 83 EC ? 44 8B E2", false, &ResizeBuffers::oResizeBuffers, ResizeBuffers::hkResizeBuffers);
    CreateHook("OnClientOutput", "engine2.dll", "4C 8B DC 49 89 5B ? 49 89 6B ? 49 89 73 ? 57 41 56 41 57 48 83 EC", false, &OnClientOutput::oOnClientOutput, OnClientOutput::hkOnClientOutput);
    CreateHook("RelativeMouseMode", "inputsystem.dll", "48 89 6C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 56 48 83 EC ? 0F B6 F2", false, &RelativeMouseMode::oSetRelativeMouseMode, RelativeMouseMode::hkSetRelativeMouseMode);
    CreateHook("MouseInput", "client.dll", "40 53 48 83 EC 20 80 B9 BC 0B 00 00 00 48 8B D9 0F 85 81 00 00 00 48 8B 0D", false, &MouseInput::oMouseInput, MouseInput::hkMouseInput);
    CreateHook("AddEntity", "client.dll", "48 89 74 24 ? 57 48 83 EC ? 41 B9 ? ? ? ? 41 8B C0 41 23 C1 48 8B F2 41 83 F8 ? 48 8B F9 44 0F 45 C8 41 81 F9 ? ? ? ? 73 ? FF 81", false, &AddEntity::oAddEntity, AddEntity::hkAddEntity);
    CreateHook("RemoveEntity", "client.dll", "48 89 74 24 ? 57 48 83 EC ? 41 B9 ? ? ? ? 41 8B C0 41 23 C1 48 8B F2 41 83 F8 ? 48 8B F9 44 0F 45 C8 41 81 F9 ? ? ? ? 73 ? FF 89", false, &RemoveEntity::oRemoveEntity, RemoveEntity::hkRemoveEntity);
    CreateHook("CreateMove", "client.dll", "85 D2 0F 85 ? ? ? ? 48 8B C4 44 88 40", false, &CreateMove::oCreateMove, CreateMove::hkCreateMove);
	CreateHook("NetworkGameClientWrapper", "engine2.dll", "40 53 48 83 EC ? 48 8B D9 48 8B 0D ? ? ? ? 48 8B 01 FF 50", false, &NetworkGameClientWrapper::oNetworkGameClientWrapper, NetworkGameClientWrapper::hkNetworkGameClientWrapper);
	CreateHook("ValidateUserCommand", "client.dll", "85 D2 0F 85 ? ? ? ? 48 89 5C 24 ? 56", false, &ValidateUserCommand::oValidateUserCommand, ValidateUserCommand::hkValidateUserCommand);    
    return true;
}

void HooksManager::Destroy()
{
    Cache::Cleanup();
    RenderStackSystem::Clear();

    MH_DisableHook(MH_ALL_HOOKS);
    MH_RemoveHook(MH_ALL_HOOKS);
    MH_Uninitialize();

    Renderer::Destroy();
}

template<typename T>
inline void HooksManager::CreateHook(const std::string& name, const char* moduleName, const char* pattern, bool relative, T** original, void* detour)
{
    auto patternAddr = Utils::Memory::SignatureScan(moduleName, pattern);

    if (!patternAddr)
    {
        MESSAGE_ERROR("failed to find pattern for: %s", name.c_str());
        return;
    }

    uint8_t* address = relative ? Utils::Memory::RelativeAddress(patternAddr, 1, 5) : patternAddr;

    if (MH_CreateHook(address, reinterpret_cast<void*>(detour), reinterpret_cast<void**>(original)) != MH_OK)
    {
        MESSAGE_ERROR("failed to create hook for: %s", name.c_str());
        return;
    }

    if (MH_EnableHook(address) != MH_OK)
    {
        MESSAGE_ERROR("failed  to enable hook for: %s", name.c_str());
        return;
    }

    MESSAGE_INFO("successfully hooked: %s", name.c_str());
}
