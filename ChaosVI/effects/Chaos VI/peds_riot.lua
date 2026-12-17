-- How it works is in _crowd.lua.
chaos.effect{
    name = "Peds Riot",
    category = "Peds",
    type = "long",
    conflict = "peds",
    desc = "Every NPC within about 120 m gets a random set of weapons and fights the nearest other one, and you.",
    usable = function() return chaos.canScan() end,
    start = function() ChaosVI.crowdStart(false) end,
    tick = function() ChaosVI.crowdTick() end,
    stop = function() ChaosVI.crowdStop() end,
}
