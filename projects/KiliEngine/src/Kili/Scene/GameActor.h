#pragma once
#include "ActorComponent.h"
#include "Tags.h"
#include "Kili/Transform.h"
#include "Kili/Core/Core.h"

namespace Kili
{
    enum ActorFlag : uint8_t
    {
        ActorFlagNone = BIT(0),
        ActorFlagHidden = BIT(1),
        ActorFlagPaused = BIT(2),
        ActorFlagDead = BIT(3),
    };
    
    /**
     * Game Actor, object that act as a collection of Actor Components and populate the scene.
     * Example : camera, mesh actor, player, enemy, etc.
     */
    class GameActor
    {
    private:
        WorldTransform mTransform;
        std::string mName;
        std::vector<ActorComponent*> mComps;
        uint32_t mTags = 0;
        uint8_t mFlags = 0;
        
        void addComponent(ActorComponent* component);
        void addComponents(const std::vector<ActorComponent*>& components);
        
        friend class World;
        
        void updateComponents();
        
    protected:
        virtual void update() = 0;
        
    public:
        [[nodiscard]] bool hasFlag(const ActorFlag flag) const { return mFlags & flag; }
        /** Return true if at least one flag is present. **/
        [[nodiscard]] bool hasAnyFlag(const uint8_t flags) const { return (mFlags & flags) != 0; }
        /** Return true if all the flags are present. **/
        [[nodiscard]] bool hasFlags(const uint8_t flags) const { return (mFlags & flags) == flags; }
        
        [[nodiscard]] bool hasTag(const GameplayTag::ActorTag tag) const { return mTags & tag; }
        /** Return true if at least one tag is present. **/
        [[nodiscard]] bool hasAnyTag(const uint32_t tags) const { return (mTags & tags) != 0; }
        /** Return true if all the tags are present. **/
        [[nodiscard]] bool hasTags(const uint32_t tags) const { return (mTags & tags) == tags; }
    };
}
