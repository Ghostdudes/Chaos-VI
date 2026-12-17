chaos.effect{
    name = "Who Am I?",
    category = "Player",
    type = "long",
    conflict = "body swap",
    desc = "You wear a random stranger's look until it runs out: a man's as Jason, a woman's as Lucia. You're still you to the game (missions, phone, shops), and your own look comes back at the end.",
    usable = function() return chaos.canChangeBody("stranger") end,
    start = function() chaos.changeBody("stranger") end,
    stop = function() chaos.restoreBody("stranger") end,
}
