chaos.effect{
    name = "Boomazoom",
    category = "Vehicles",
    type = "instant",
    desc = "Your ride becomes a Boomazoom mobility scooter. On foot you get one wherever you are: walking, swimming, falling or flying through the air (you keep going, on the scooter).",
    usable = function() return chaos.canSwapVehicle("boomazoom") end,
    start = function() chaos.swapVehicle("boomazoom") end,
}
