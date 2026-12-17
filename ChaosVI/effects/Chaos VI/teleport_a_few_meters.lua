chaos.effect{
    name = "Teleport a Few Meters",
    category = "Teleport",
    type = "instant",
    desc = "You blink a couple of metres away.",
    usable = function() return ChaosVI.canTeleport() end,
    start = function() ChaosVI.hop(2, 5) end,
}
