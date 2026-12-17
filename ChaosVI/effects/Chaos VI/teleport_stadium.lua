-- The place is in _teleports.lua.
chaos.effect{
    name = "Teleport to Allied Crystal Stadium",
    category = "Teleport",
    type = "instant",
    desc = "You're taken to Allied Crystal Stadium.",
    usable = function() return ChaosVI.canTeleport() end,
    start = function() ChaosVI.go(ChaosVI.placeByKey.stadium) end,
}
