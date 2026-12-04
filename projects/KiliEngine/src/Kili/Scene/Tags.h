#pragma once
#include "Kili/Core/Core.h"

namespace Kili::GameplayTag
{
    enum ActorTag : uint8_t
    {
        None =      BIT(0),
        Default =   BIT(1),
        Tag1 =      BIT(2),
        Tag2 =      BIT(3),
        Tag3 =      BIT(4),
        Tag4 =      BIT(5),
        Tag5 =      BIT(6),
        Max =       BIT(7),
    };
}
