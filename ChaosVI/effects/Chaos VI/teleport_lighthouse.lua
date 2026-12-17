-- The place is in _teleports.lua.
chaos.effect{
    name = "Teleport to the Lighthouse",
    category = "Teleport",
    type = "instant",
    desc = "You're taken to the lighthouse in Lummox County.",
    usable = function() return ChaosVI.canTeleport() end,
    start = function() ChaosVI.go(ChaosVI.placeByKey.lighthouse) end,
}
