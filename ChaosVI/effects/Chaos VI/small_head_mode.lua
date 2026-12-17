chaos.effect{
    name = "Small Head Mode",
    category = "Player",
    type = "long",
    conflict = "head",
    desc = "Your head shrinks to a tiny pea.",
    usable = function() return chaos.canSetHead() end,
    start = function() chaos.setHead("small") end,
    stop = function() chaos.setHead(nil) end,
}
