chaos.effect{
    name = "First Person",
    category = "Player",
    type = "short",
    conflict = "camera",
    desc = "The camera goes into first person until it runs out.",
    usable = function() return chaos.canFirstPerson() end,
    start = function() chaos.firstPerson(true) end,
    stop = function() chaos.firstPerson(false) end,
}
