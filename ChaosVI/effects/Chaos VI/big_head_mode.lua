chaos.effect{
    name = "Big Head Mode",
    category = "Player",
    type = "long",
    conflict = "head",
    desc = "Your head grows to cartoon size.",
    usable = function() return chaos.canSetHead() end,
    start = function() chaos.setHead("big") end,
    stop = function() chaos.setHead(nil) end,
}
