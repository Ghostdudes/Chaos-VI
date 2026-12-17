chaos.effect{
    name = "Sandstorm",
    category = "Weather",
    type = "long",
    conflict = "weather",
    desc = "A sandstorm.",
    start = function() chaos.setWeather("sandstorm") end,
    stop = function() chaos.clearWeather() end,
}
