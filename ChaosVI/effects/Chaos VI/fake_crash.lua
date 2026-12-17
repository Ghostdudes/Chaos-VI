chaos.effect{
    name = "Fake Crash",
    category = "Time",
    type = "instant",
    desc = "The game freezes, or stutters, or slows to a crawl and freezes... then carries on.",
    start = function() chaos.fakeCrash() end,
}
