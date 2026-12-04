#pragma once
#include "Kili/Core/Core.h"

namespace Kili
{
    enum ComponentFlag : uint8_t
    {
        ComponentFlagNone = BIT(0),
        ComponentFlagHidden = BIT(1),
        ComponentFlagPaused = BIT(2),
    };
    
    /**
     * Actor Component, object representing a behavior that will be linked to a specific actor. Logic without Transform.
     * Example : rigidbody component, playerMovement component, etc.
     */
    class ActorComponent
    {
    private:
        std::string mName;
        uint8_t mFlags = 0;
        
    public:
        [[nodiscard]] bool hasFlag(const ComponentFlag flag) const { return mFlags & flag; }
        /** Return true if at least one flag is present. **/
        [[nodiscard]] bool hasAnyFlag(const uint8_t flags) const { return (mFlags & flags) != 0; }
        /** Return true if all the flags are present. **/
        [[nodiscard]] bool hasFlags(const uint8_t flags) const { return (mFlags & flags) == flags; }
        
        virtual void update() = 0;
    };
}
