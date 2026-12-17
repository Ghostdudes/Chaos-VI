chaos.effect{
    name = "Spawn Tanks",
    category = "Vehicles",
    type = "instant",
    desc = "Four hostile tanks surround you.",
    usable = function() return chaos.canSpawnHostiles() end,
    start = function() chaos.spawnHostiles("tanks") end,
}
