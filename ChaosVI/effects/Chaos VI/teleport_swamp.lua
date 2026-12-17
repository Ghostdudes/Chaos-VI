-- The place is in _teleports.lua.
chaos.effect{
    name = "Teleport to Buckskin Swamp",
    category = "Teleport",
    type = "instant",
    desc = "You're dropped in Buckskin Swamp. Mind the gators.",
    usable = function() return ChaosVI.canTeleport() end,
    start = function() ChaosVI.go(ChaosVI.placeByKey.swamp) end,
}
