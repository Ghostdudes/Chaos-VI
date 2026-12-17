-- The place is in _teleports.lua.
chaos.effect{
    name = "Teleport to Wild Hog Point",
    category = "Teleport",
    type = "instant",
    desc = "You're taken to Wild Hog Point.",
    usable = function() return ChaosVI.canTeleport() end,
    start = function() ChaosVI.go(ChaosVI.placeByKey.wildhog) end,
}
