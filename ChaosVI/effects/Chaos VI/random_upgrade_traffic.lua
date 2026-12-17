chaos.effect{
    name = "Random Upgrade Traffic",
    category = "Vehicles",
    type = "short",
    desc = "Every vehicle within 200 m, and every one you come near, gets random parts: body kit, rims, tires, paint, livery...",
    usable = function() return chaos.canScan() and chaos.canUpgrade() end,
    start = function() chaos.upgradeTraffic(true) end,
    stop = function() chaos.upgradeTraffic(false) end,
}
