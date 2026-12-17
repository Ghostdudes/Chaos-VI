-- Remember This Spot / Back To That Spot: chaos.save keeps a value for your pack between sessions (chaos.load reads
-- it back). Here, where you were standing and which way you faced.
chaos.effect{
    name = "Remember This Spot",
    category = "Teleport",
    type = "instant",
    startsOff = true,
    desc = "Remembers where you are, for Back To That Spot.",
    start = function()
        local p = chaos.coords()
        local h = ENTITY.GET_ENTITY_HEADING(chaos.player())
        chaos.save("spot", string.format("%.2f %.2f %.2f %.1f", p.x, p.y, p.z, h))
        chaos.notify("Spot remembered")
    end,
}
