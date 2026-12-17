chaos.effect{
    name = "Huge Player",
    category = "Player",
    type = "long",
    conflict = "player size",
    desc = "You grow to twice your size.",
    usable = function() return chaos.canResize() end,
    start = function() chaos.playerSize(2.0) end,
    stop = function() chaos.playerSize(nil) end,
}
