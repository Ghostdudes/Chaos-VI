-- chaos.godMode rather than SET_ENTITY_INVINCIBLE alone: the safe landing after a yeet then leaves it on.

chaos.effect{
    name = "God Mode",
    category = "Player",
    type = "short",
    conflict = "god mode",
    desc = "Nothing hurts you for a while.",
    start = function() chaos.godMode(true) end,
    stop = function() chaos.godMode(false) end,
}
