#include "cache.h"

void Cache::PushToCache(C_BaseEntity* pEntity, C_BaseHandle baseHandle, CCSPlayerController* pController, int entityIndex)
{
	std::unique_lock lock(sharedMutex);

	EntityMap[pEntity] = { pEntity,baseHandle,pController,entityIndex };
}

void Cache::RemoveFromCache(C_BaseEntity* pEntity)
{
	std::unique_lock lock(sharedMutex);
	EntityMap.erase(pEntity);
}

void Cache::Cleanup()
{
	std::unique_lock lock(sharedMutex);
	EntityMap.clear();
}


void Cache::PreUpdate()
{
	if (Interfaces::pEngineClient->IsConnected() && Interfaces::pEngineClient->IsInGame())
	{
		if (preCacheUpdated)
			return;

		const auto maxEntities = EntitySystem::GetHighestEntityIndex();
		if (maxEntities <= 0)
			return;

		for (int i = 0; i <= maxEntities; i++)
		{
			C_BaseEntity* pEntity = EntitySystem::GetEntityByIndex(i);
			if (!pEntity)
				continue;

			static CCSPlayerController* pController = nullptr;
			if (pEntity->IsEntityPlayerController()) {
				pController = (CCSPlayerController*)pEntity;
			}

			MESSAGE_INFO("added entity %s with index %d handle %d", pEntity->GetSchemaClassBinding()->szName, i, pEntity->GetEntityHandle().GetEntryIndex());

			Cache::PushToCache(pEntity, pEntity->GetEntityHandle(), pController, i);
		}

		preCacheUpdated = true;
	}
}

std::vector<Cache::Entities> Cache::GetEntitiesFromCache()
{
	std::shared_lock lock(sharedMutex);

	std::vector<Entities> entities;

	entities.reserve(EntityMap.size());

	for (auto& [key, info] : EntityMap)
		entities.push_back(info);

	return entities;
}
