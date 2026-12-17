chaos.effect{
    name = "Detonate Current Vehicle",
    category = "Vehicles",
    type = "instant",
    desc = "Your vehicle beeps for 5 seconds, faster and faster, then blows up. Get out!",
    usable = function() return chaos.vehicle() ~= nil and not chaos.detonating() end,
    start = function() chaos.detonate() end,
}
