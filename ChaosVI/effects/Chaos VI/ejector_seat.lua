chaos.effect{
    name = "Ejector Seat",
    category = "Vehicles",
    type = "instant",
    conflict = "vehicle exit",
    desc = "Out of your vehicle and straight up. You land safely.",
    usable = function() return chaos.vehicle() ~= nil end,
    start = function() chaos.eject() end,
}
