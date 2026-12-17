chaos.effect{
    name = "Suspect Is a Furry",
    category = "Player",
    type = "long",
    conflict = "body swap",
    desc = "You put on a fursuit head, and the police want you: +3 stars. Off again when it runs out (the stars stay).",
    usable = function() return chaos.canChangeBody("fursuit") end,
    start = function() chaos.changeBody("fursuit") end,
    stop = function() chaos.restoreBody("fursuit") end,
}
