-- Reads the spot Remember This Spot saved; only comes up once there is one.
local function spot()
    local s = chaos.load("spot")
    if not s then return nil end
    local x, y, z, h = s:match("^(%S+) (%S+) (%S+) (%S+)$")
    if not h then return nil end
    return tonumber(x), tonumber(y), tonumber(z), tonumber(h)
end

chaos.effect{
    name = "Back To That Spot",
    category = "Teleport",
    type = "instant",
    startsOff = true,
    desc = "Takes you back to the spot you remembered, even from an earlier session. Your vehicle comes along.",
    usable = function() return spot() ~= nil end,
    start = function()
        local x, y, z, h = spot()
        if not x then return end
        local who = chaos.mover()  -- your vehicle if you're in one
        ENTITY.SET_ENTITY_COORDS(who, chaos.vec(x, y, z), false, false, false, false, -1.0)
        ENTITY.SET_ENTITY_HEADING(who, h)
        chaos.notify("Back to that spot")
    end,
}
