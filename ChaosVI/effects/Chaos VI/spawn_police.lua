chaos.effect{
    name = "Spawn Police",
    category = "Peds",
    type = "instant",
    desc = "A cop or two appear right next to you, and they're after you.",
    usable = function() return chaos.canSpawnHostiles() end,
    start = function() chaos.spawnHostiles("police") end,
}
