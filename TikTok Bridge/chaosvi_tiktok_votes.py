"""Chaos VI TikTok voting bridge.

Lets your TikTok LIVE's comments vote on Chaos VI's next effect: a comment that is just a number from the ballot (1-4,
or 5-8 the next round) is a vote. Everything is set in the game, in Chaos VI's menu (Ctrl+.) > Voting: switch on
TikTok Voting and type your TikTok Username there. Then leave this window open while you're live.

What talks to what:
  - This script <-> the game: http://127.0.0.1:<port>, this PC only. The port is asked for on the first run and kept
    in bridge_port.txt beside this script; Chaos VI's Overlay Port Number (menu > Voting) must be the same.
  - This script <-> TikTok: the TikTokLive library watches your LIVE as a guest, with no login. To connect, it asks
    Euler Stream's signing service (api.eulerstream.com) to sign TikTok's address, so that service sees which
    username you watch. No TikTok account or password is used.

Twitch needs no bridge: Chaos VI reads Twitch chat itself (Voting > Twitch Voting and Twitch Channel).
"""
import asyncio
import json
import os
import time
import urllib.parse
import urllib.request

from TikTokLive import TikTokLiveClient
from TikTokLive.events import CommentEvent, ConnectEvent, DisconnectEvent, LiveEndEvent

PORT_FILE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "bridge_port.txt")

def pick_port():
    """The port Chaos VI listens on: asked for on the first run, then read from bridge_port.txt."""
    try:
        with open(PORT_FILE, encoding="utf-8") as f:
            port = int(f.read().strip())
        if 1024 <= port <= 65535:
            return port
    except (OSError, ValueError):
        pass
    print("First run: which port should the bridge use to reach Chaos VI?")
    print("Press Enter for 9091 (the usual one), or type another (1024-65535) if a program already uses 9091.")
    while True:
        text = input("Port [9091]: ").strip()
        if not text:
            port = 9091
            break
        if text.isdigit() and 1024 <= int(text) <= 65535:
            port = int(text)
            break
        print("Type a number from 1024 to 65535, or just press Enter.")
    with open(PORT_FILE, "w", encoding="utf-8") as f:
        f.write(str(port))
    print(f"Saved. To change it later, delete {os.path.basename(PORT_FILE)} and start the bridge again.")
    return port

PORTS = (pick_port(),)
print(f"Using port {PORTS[0]}. In the game, set Chaos VI's menu (Ctrl+.) > Voting > Overlay Port Number to {PORTS[0]}.", flush=True)
CHECK_EVERY = 2.0    # seconds between check-ins with the game
RETRY_AFTER = 15.0   # seconds before connecting to TikTok again after a failure

state = "starting"
game = None  # e.g. "http://127.0.0.1:9091" once found

def say(text):
    print(time.strftime("%H:%M:%S"), text, flush=True)

def set_state(text):
    global state
    if text != state:
        state = text
        say(text)

def ask(base, path, timeout):
    try:
        with urllib.request.urlopen(base + path, timeout=timeout) as r:
            return json.loads(r.read().decode("utf-8"))
    except Exception:
        return None

def is_chaos(cfg):
    return isinstance(cfg, dict) and "on" in cfg and "user" in cfg and cfg.get("mod", "chaos") == "chaos"

def check_in():
    """Tell Chaos VI how we are; returns its settings {"on": bool, "user": str}, or None when it isn't running.
    Another program on the port doesn't answer like Chaos VI, so it's skipped."""
    global game
    q = "/bridge?state=" + urllib.parse.quote(state[:60])
    if game:
        cfg = ask(game, q, 1.5)
        if is_chaos(cfg):
            return cfg
        game = None
    for port in PORTS:
        base = f"http://127.0.0.1:{port}"
        cfg = ask(base, q, 0.5)
        if is_chaos(cfg):
            game = base
            say(f"found Chaos VI at {base}")
            return cfg
    return None

def send_vote(user, n):
    if not game:
        return None
    try:
        with urllib.request.urlopen(f"{game}/vote?{urllib.parse.urlencode({'user': user, 'n': n})}", timeout=1.5) as r:
            return r.read().decode("utf-8", "replace").strip()
    except Exception:
        return None

def make_client(username):
    client = TikTokLiveClient(unique_id=username)

    @client.on(ConnectEvent)
    async def on_connect(_):
        set_state(f"connected to @{username}: comments 1-8 vote")

    @client.on(DisconnectEvent)
    async def on_disconnect(_):
        set_state("disconnected from TikTok, retrying")

    @client.on(LiveEndEvent)
    async def on_end(_):
        set_state("your LIVE ended")

    @client.on(CommentEvent)
    async def on_comment(event):
        text = (event.comment or "").strip().lstrip("#").strip()
        if len(text) != 1 or text not in "12345678":
            return
        user = getattr(event.user, "unique_id", "") or getattr(event.user, "nickname", "") or "?"
        await asyncio.to_thread(send_vote, user, text)

    return client

async def main():
    print(__doc__)
    client, task, current = None, None, ""
    retry_at = 0.0
    while True:
        cfg = await asyncio.to_thread(check_in)
        if cfg is None:
            want = ""
            set_state("waiting for the game (start GTA VI with Chaos VI, and switch on TikTok Voting)")
        else:
            want = cfg.get("user", "") if cfg.get("on") else ""
            if not cfg.get("on"):
                set_state("TikTok Voting is off in Chaos VI's menu (Ctrl+. > Voting)")
            elif not want:
                set_state("type your TikTok Username in Chaos VI's menu (Ctrl+. > Voting)")

        # The username changed, voting was switched off, or the connection dropped: let go of TikTok.
        if client and (want != current or (task and task.done())):
            try:
                await client.disconnect()
            except Exception:
                pass
            client, task = None, None
            if want == current:
                retry_at = time.monotonic() + RETRY_AFTER
        current = want

        if want and not client and time.monotonic() >= retry_at:
            set_state(f"connecting to @{want}")
            client = make_client(want)
            try:
                task = await client.start(fetch_live_check=True)
            except Exception as e:
                name = type(e).__name__
                set_state(f"@{want} isn't live" if "Offline" in name else f"can't connect ({name}), retrying")
                client, task = None, None
                retry_at = time.monotonic() + RETRY_AFTER
        await asyncio.sleep(CHECK_EVERY)

if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        pass
