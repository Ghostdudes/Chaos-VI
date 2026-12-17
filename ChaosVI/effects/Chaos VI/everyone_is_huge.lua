chaos.effect{
    name = "Everyone Is Huge",
    category = "Peds",
    type = "long",
    conflict = "player size",
    desc = "Everyone grows to twice their size, you included.",
    usable = function() return chaos.canResize() and chaos.canScan() end,
    start = function() chaos.everyoneSize(2.0) end,
    stop = function() chaos.everyoneSize(nil) end,
}
