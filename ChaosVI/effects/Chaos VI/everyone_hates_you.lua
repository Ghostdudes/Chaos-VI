-- How it works is in _crowd.lua.
chaos.effect{
    name = "Everyone Hates You",
    category = "Peds",
    type = "long",
    conflict = "peds",
    desc = "Everyone nearby comes at you with their fists.",
    usable = function() return chaos.canScan() end,
    start = function() ChaosVI.crowdStart(true) end,
    tick = function() ChaosVI.crowdTick() end,
    stop = function() ChaosVI.crowdStop() end,
}
