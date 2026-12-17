chaos.effect{
    name = "Pea Soup",
    category = "Weather",
    type = "long",
    conflict = "weather",
    desc = "Thick fog.",
    start = function() chaos.setWeather("am_veryfoggy") end,
    stop = function() chaos.clearWeather() end,
}
