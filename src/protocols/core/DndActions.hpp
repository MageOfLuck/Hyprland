#pragma once

#include <wayland-server-protocol.h>
#include <cstdint>
#include <initializer_list>

namespace DndActions {
    constexpr auto                              COPY = WL_DATA_DEVICE_MANAGER_DND_ACTION_COPY;
    constexpr auto                              MOVE = WL_DATA_DEVICE_MANAGER_DND_ACTION_MOVE;
    constexpr auto                              ASK  = WL_DATA_DEVICE_MANAGER_DND_ACTION_ASK;
    constexpr auto                              NONE = WL_DATA_DEVICE_MANAGER_DND_ACTION_NONE;

    constexpr wl_data_device_manager_dnd_action chooseAction(uint32_t source, uint32_t destination, uint32_t preferred, bool ctrl = false, bool shift = false) {
        const auto common = source & destination;
        // An explicit modifier wins only when both clients support its action.
        if (shift && (common & MOVE))
            return MOVE;
        if (ctrl && (common & COPY))
            return COPY;
        if (preferred && (common & preferred) == preferred && !(preferred & (preferred - 1)))
            return wl_data_device_manager_dnd_action(preferred);
        // Preserve Hyprland's move preference when neither client requests a specific action.
        for (auto action : {MOVE, COPY, ASK}) {
            if (common & action)
                return action;
        }
        return NONE;
    }
}
