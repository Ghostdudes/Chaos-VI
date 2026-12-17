-- heal_me.ogg next to this file plays when Heal Me starts: a sound named like an effect's .lua file is its sound.
-- An instant effect calling game commands by name (NAMESPACE.COMMAND, as in the native list).
chaos.effect{
    name = "Heal Me",
    category = "Player",           -- an existing category adds to it
    type = "instant",
    desc = "Puts your health back to full.",
    startsOff = true,
    start = function()
        local me = chaos.player()
        local full = ENTITY.GET_ENTITY_MAX_HEALTH(me, false)
        ENTITY.SET_ENTITY_HEALTH(me, full, nil, false, false)   -- nil for "no entity"
        chaos.notify("Healed by Lua")
    end,
}
