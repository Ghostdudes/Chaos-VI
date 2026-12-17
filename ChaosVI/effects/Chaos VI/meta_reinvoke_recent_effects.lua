chaos.effect{
    name = "Re-Invoke Recent Effects (Meta)",
    category = "Meta",
    type = "instant",
    desc = "The last three effects happen again.",
    usable = function() return chaos.hasHistory() end,
    start = function() chaos.reinvoke() end,
}
