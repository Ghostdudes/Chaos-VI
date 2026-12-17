chaos.effect{
    name = "Random Outfit",
    category = "Player",
    type = "instant",
    desc = "You're dressed in a random outfit from the game's clothes: top, legs and shoes, maybe a jacket, hat or glasses.",
    usable = function() return chaos.canRandomOutfit() end,
    start = function() chaos.randomOutfit() end,
}
