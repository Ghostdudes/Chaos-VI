-- The map waypoint, read when the effect starts. Its height is only tried first: the ground there wins.
chaos.effect{
    name = "Teleport to Waypoint",
    category = "Teleport",
    type = "instant",
    desc = "You're taken to the waypoint on your map.",
    usable = function() return ChaosVI.canTeleport() and HUD.IS_WAYPOINT_ACTIVE() end,
    start = function()
        local w = MAP._GET_WAYPOINT_COORDS()
        chaos.teleport(w, {name = "the waypoint", mode = "hint"})
    end,
}
