chaos.effect{
    name = "Invisible Wall",
    category = "Props",
    type = "instant",
    desc = "An invisible wall pops up right in front of you. Watch out.",
    usable = function() return chaos.canInvisibleWall() end,
    start = function() chaos.invisibleWall() end,
}
