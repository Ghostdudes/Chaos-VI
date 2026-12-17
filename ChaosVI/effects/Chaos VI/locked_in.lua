chaos.effect{
    name = "Locked In",
    category = "Vehicles",
    type = "short",
    conflict = "vehicle exit",
    desc = "You can't get out of your vehicle until it runs out: the doors lock and you're put back in if you leave.",
    usable = function() return chaos.vehicle() ~= nil end,
    start = function() chaos.lockIn(true) end,
    stop = function() chaos.lockIn(false) end,
}
