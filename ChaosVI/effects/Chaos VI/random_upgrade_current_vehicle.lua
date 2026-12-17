chaos.effect{
    name = "Random Upgrade Current Vehicle",
    category = "Vehicles",
    type = "instant",
    desc = "Your vehicle gets random parts from the ones it takes: body kit, rims, tires, paint, livery, lights, tint, engine...",
    usable = function() return chaos.vehicle() ~= nil and chaos.canUpgrade() end,
    start = function() chaos.upgradeVehicle() end,
}
