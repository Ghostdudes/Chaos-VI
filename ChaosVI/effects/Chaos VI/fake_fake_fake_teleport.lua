-- How the fakes work is in _teleports.lua (ChaosVI.fake).
chaos.effect{
    name = "Fake Fake Fake Teleport",
    category = "Teleport",
    type = "instant",
    desc = "There, back, there for real... and back again.",
    usable = function() return ChaosVI.canTeleport() end,
    start = function() ChaosVI.fake(3) end,
}
