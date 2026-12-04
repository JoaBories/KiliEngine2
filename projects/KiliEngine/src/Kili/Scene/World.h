#pragma once
#include "GameActor.h"
#include "GameSystem.h"
#include "Tags.h"

namespace Kili
{
    class World
    {
    private:
        std::vector<GameActor*> mGameActors;
        
        friend class Engine;
        void updateActors() const;
        void flushDeadActors();
        void flushAllActors();
    
    public:
        
        [[nodiscard]] GameActor* GetActorWithTag(GameplayTag::ActorTag tag) const;
        [[nodiscard]] std::vector<GameActor*> GetActorsByTag(GameplayTag::ActorTag tag) const;
        [[nodiscard]] GameActor* GetActorWithTags(uint32_t tags) const;
        [[nodiscard]] std::vector<GameActor*> GetActorsByTags(uint32_t tags) const;
        
        template<typename ActorClass> ActorClass* GetActorOfClass() const
        {
            for (GameActor* a : mGameActors)
                if (ActorClass* actor = dynamic_cast<ActorClass*>(a)) return actor;
            return nullptr;
        }

        template<typename ActorClass> std::vector<ActorClass*> GetActorsOfClass() const
        {
            std::vector<ActorClass*> actors = {};
            for (GameActor* a : mGameActors)
                if (ActorClass* actor = dynamic_cast<ActorClass*>(a)) actors.push_back(actor);
            return actors;
        }
    };
}
