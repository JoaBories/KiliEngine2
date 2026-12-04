#include "klpch.h"
#include "GameActor.h"

namespace Kili
{
    void GameActor::addComponent(ActorComponent* component)
    {
        if (component) mComps.emplace_back(component);
    }

    void GameActor::addComponents(const std::vector<ActorComponent*>& components)
    {
        mComps.reserve(mComps.size() + components.size());
        
        for (ActorComponent* component : components)
        {
            mComps.emplace_back(component);
        }
    }

    void GameActor::updateComponents()
    {
        for (ActorComponent* component : mComps)
        {
            if (!component->hasFlag(ComponentFlagPaused)) component->update();
        }
    }
}
