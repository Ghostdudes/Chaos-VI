chaos.effect{
    name = "Turbo Boost",
    category = "Vehicles",
    type = "instant",
    desc = "Your vehicle shoots forward.",
    usable = function() return chaos.vehicle() ~= nil end,
    start = function() VEHICLE.SET_VEHICLE_FORWARD_SPEED(chaos.vehicle(), 55.0, false) end,
}
