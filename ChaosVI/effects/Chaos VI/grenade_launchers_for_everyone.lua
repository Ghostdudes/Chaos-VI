chaos.effect{
    name = "Grenade Launchers For Everyone",
    category = "Peds",
    type = "instant",
    desc = "You and everyone around you get a grenade launcher.",
    usable = function() return chaos.canGiveLaunchers() end,
    start = function() chaos.launchersForEveryone() end,
}
