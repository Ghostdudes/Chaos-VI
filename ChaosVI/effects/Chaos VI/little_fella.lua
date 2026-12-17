chaos.effect{
    name = "Little Fella",
    category = "Player",
    type = "long",
    conflict = "player size",
    desc = "You shrink to half your size.",
    usable = function() return chaos.canResize() end,
    start = function() chaos.playerSize(0.5) end,
    stop = function() chaos.playerSize(nil) end,
}
