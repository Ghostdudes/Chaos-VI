-- The place is in _teleports.lua.
chaos.effect{
    name = "Teleport to Leonida State Prison",
    category = "Teleport",
    type = "instant",
    desc = "You're taken to Leonida State Prison.",
    usable = function() return ChaosVI.canTeleport() end,
    start = function() ChaosVI.go(ChaosVI.placeByKey.prison) end,
}
