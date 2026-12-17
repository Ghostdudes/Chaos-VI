-- In a vehicle it stops and you get out first. Lucia, or an animal, becomes a man for it (the game's is a man's).

chaos.effect{
    name = "Take a Piss",
    category = "Player",
    type = "instant",
    conflict = "vehicle exit",
    desc = "You stop right where you are and take a leak. You can't move until you're done.",
    usable = function()
        local me = chaos.player()
        return not chaos.peeing() and me:exists() and not PED.IS_PED_DEAD_OR_DYING(me, true)
    end,
    start = function() chaos.takeAPiss() end,
}
