chaos.effect{
    name = "Double Combo Time (Meta)",
    category = "Meta",
    type = "meta",
    conflict = "effect count",
    desc = "Each time the timer runs out, four more random effects come with the new one.",
    start = function() chaos.setComboEffects(4) end,
    stop = function() chaos.setComboEffects(0) end,
}
