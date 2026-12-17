chaos.effect{
    name = "Hurricane",
    category = "Weather",
    type = "long",
    conflict = "weather",
    desc = "Hurricane weather.",
    start = function() chaos.setWeather("am_hurricane") end,
    stop = function() chaos.clearWeather() end,
}
