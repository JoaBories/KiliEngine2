#include "klpch.h"
#include "World.h"

namespace Kili
{
    void World::updateActors() const
    {
        for (GameActor* actor : mGameActors)
        {
            if (!actor->hasFlag(ActorFlagPaused))
            {
                actor->update();
                actor->updateComponents();
            }
        }
    }

    void World::flushDeadActors()
    {
        std::vector<GameActor*> dead; // collect dead

        auto actorIterator = mGameActors.begin();
        while (actorIterator != mGameActors.end()) // iterate trough actors
        {
            if ((*actorIterator)->hasFlag(ActorFlagDead)) // if dead remove it from list and add it in dead
            {
                dead.push_back(*actorIterator);
                actorIterator = mGameActors.erase(actorIterator);     // remove dead actor and return next iterator
            }
            else ++actorIterator;
        }
    
        for (const GameActor* actor : dead)
        {
            if (actor) delete actor;
        }
    }

    void World::flushAllActors()
    {
        for (const GameActor* actor : mGameActors)
        {
            if (actor) delete actor;
        }
        mGameActors.clear();
    }

    GameActor* World::GetActorWithTag(const GameplayTag::ActorTag tag) const
    {
        for (GameActor* a : mGameActors)
            if (a->hasTag(tag)) return a;
        return nullptr;
    }

    std::vector<GameActor*> World::GetActorsByTag(const GameplayTag::ActorTag tag) const
    {
        std::vector<GameActor*> actors = {};
        for (GameActor* a : mGameActors)
            if (a->hasTag(tag)) actors.push_back(a);
        return actors;
    }

    GameActor* World::GetActorWithTags(const uint32_t tags) const
    {
        for (GameActor* a : mGameActors)
            if (a->hasTags(tags)) return a;
        return nullptr;
    }

    std::vector<GameActor*> World::GetActorsByTags(const uint32_t tags) const
    {
        std::vector<GameActor*> actors = {};
        for (GameActor* a : mGameActors)
            if (a->hasTags(tags)) actors.push_back(a);
        return actors;
    }
}
