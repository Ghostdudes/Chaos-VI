chaos.effect{
    name = "Ragdoll",
    category = "Player",
    type = "instant",
    desc = "You fall over.",
    usable = function() return chaos.vehicle() == nil and not chaos.knockedOut() and chaos.player():exists() end,
    start = function() chaos.knockOut() end,
}
