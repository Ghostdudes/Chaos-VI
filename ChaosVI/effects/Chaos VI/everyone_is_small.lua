chaos.effect{
    name = "Everyone Is Small",
    category = "Peds",
    type = "long",
    conflict = "player size",
    desc = "Everyone shrinks to half size, you included.",
    usable = function() return chaos.canResize() and chaos.canScan() end,
    start = function() chaos.everyoneSize(0.5) end,
    stop = function() chaos.everyoneSize(nil) end,
}
