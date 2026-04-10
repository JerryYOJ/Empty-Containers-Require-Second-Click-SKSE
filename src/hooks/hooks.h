#include <MinHook.h>

#include "EmptyContainerDoubleClick/EmptyContainerDoubleClick.h"

namespace Hooks {
    void Install() { 
        MH_Initialize();

        EmptyContainerDoubleClick::Install();

        MH_EnableHook(MH_ALL_HOOKS);
        return;
    }
}