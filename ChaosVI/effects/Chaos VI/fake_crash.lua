chaos.effect{
    name = "Fake Crash",
    category = "Time",
    type = "instant",
    desc = "The game freezes, or stutters, or slows to a crawl and freezes... then carries on.",
    usable = function() return chaos.canFakeCrash() end,
    start = function() chaos.fakeCrash() end,
}
