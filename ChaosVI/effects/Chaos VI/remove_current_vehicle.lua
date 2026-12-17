chaos.effect{
    name = "Remove Current Vehicle",
    category = "Vehicles",
    type = "instant",
    conflict = "vehicle exit",
    desc = "Your vehicle vanishes and you fly on at its speed. You land safely.",
    usable = function() return chaos.canRemoveVehicle() end,
    start = function() chaos.removeVehicle() end,
}
