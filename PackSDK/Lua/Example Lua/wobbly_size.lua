-- Wobbly Size: you keep growing and shrinking, between 0.6x and 1.6x, about every 2.5 s.
-- chaos.setScale uses the game's own ped scale, as Huge Player does; it has to be set again every frame.
-- conflict = "player size" keeps it from running with Little Fella, Huge Player or Everyone Is Small/Huge.
local t = 0

chaos.effect{
    name = "Wobbly Size",
    category = "Player",
    type = "short",
    conflict = "player size",
    startsOff = true,
    desc = "You keep growing and shrinking.",
    usable = function() return chaos.canScale() end,
    start = function() t = 0 end,
    tick = function(dt)
        t = t + dt
        chaos.setScale(chaos.player(), 1.1 + 0.5 * math.sin(t * 2.5))
    end,
    stop = function() chaos.clearScale(chaos.player()) end,  -- your own size again
}
