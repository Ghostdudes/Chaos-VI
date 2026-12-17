chaos.effect{
    name = "Kickflip",
    category = "Player",
    type = "instant",
    desc = "You, or your vehicle, pop up, do a barrel roll, land and carry on.",
    usable = function() return chaos.canKickflip() end,
    start = function() chaos.kickflip() end,
}
