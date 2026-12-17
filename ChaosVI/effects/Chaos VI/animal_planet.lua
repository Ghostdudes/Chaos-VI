chaos.effect{
    name = "Animal Planet",
    category = "Player",
    type = "long",
    conflict = "body swap",
    desc = "You become a random animal (a water one if you're swimming) until it runs out, then yourself again. In a vehicle you land on its roof.",
    usable = function() return chaos.canChangeBody("animal") end,
    start = function() chaos.changeBody("animal") end,
    stop = function() chaos.restoreBody("animal") end,
}
