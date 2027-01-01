# Playing together

Two players, each on their own computer with their own copy of the game, in
one shared world. Either can go anywhere: into the same level, another part
of it, another level or the map.

## How to play

One player hosts: run `host.bat`, or

```sh
wl3 --host            # port 27015; --host 27020 for another
```

The other joins: run `join.bat`, which asks for the host's address, or

```sh
wl3 --join 192.168.1.20        # or ADDRESS:PORT
```

The window's title says how it's going. The host can start playing before
anyone joins. The second player (in green) comes in where the host is, as
soon as the host is on the title screen, in a level or on the map, and not in
a menu or a cutscene. A player who loses the connection comes back in the same
way, and until then both play on alone.

**F8** takes you to where the other player is.

**Enter** opens the chat, wherever the two of you are: type, and Enter again
sends it (Esc doesn't). The game goes on meanwhile, without your keys. So while
you're connected **Space** is Start; alone, both keys are. What's said shows
over the bottom of the window for ten seconds, and the last of it again while
you type. The chat has the letters of a US keyboard; others show as `?`.

- **The network.** The host's TCP port 27015 has to be reachable. On the same
  network, let `wl3.exe` through the firewall when Windows asks. Over the
  internet, the host's router has to forward the port to the host's computer,
  or both use a VPN that joins their networks.
- **iTunes.** Apple's service for iPhones uses port 27015 inside the
  computer, on 127.0.0.1. Hosting works beside it, but to join from the same
  computer, use its network address (`host.bat` lists it), not 127.0.0.1.
- **Only play with people you trust.** What's sent isn't encrypted, there's no
  password, and the game that joins loads the other's whole state: the game
  isn't made to withstand someone who sends it harmful data. Don't leave the
  port open when you aren't playing.
- Both need the same version of the port and the same ROM (or the assets from
  it); otherwise the one joining is told so.
- **Saves.** The host plays on their own save. The second player's is
  separate, `warioland3.coop.sav`, a copy of the host's game; their own
  `warioland3.sav` isn't touched. To play it alone: `--sav PATH`.
- F5 still saves a state; F7 (load) is off while playing together.

## What's shared

| | |
| --- | --- |
| Blocks | broken or changed for both |
| Enemies, items, platforms, bosses | the same ones, in the same places |
| Coins, musical coins | one purse |
| Keys and open chests | in the same level, one player's key opens it for both |
| Treasures, power-ups, crayons, levels opened | both have them |
| The end of a level | taking a treasure ends it for both in that level |
| Transformations, being hurt, being thrown out | each player's own |

A player who leaves a level without a treasure leaves alone. Golf games, the
pause menu and the Action Help stop only the one in them.

The seeing eye door watches for both, and is shut or open for both: while it
sees either of them close by it's shut, even to one who's invisible. Everything
else that watches Wario watches the player whose game moves it.

The two pass through each other. Losing to the Hidden Figure ends the game for
both who are there.

## How it works

The code is in `src/coop`, and the game asks it a few things through
`coop.hpp` (the hooks do nothing without a partner).

Each game runs by itself at its own speed: nothing waits for the network, so
a slow connection shows as the other player being a little behind, not as a
slow game. Every frame each sends what it changed.

- **network**: a TCP connection that never waits, with messages
  (messages.hpp) after their length. A change to them needs a new `VERSION`.
- **session**: finding each other, where each is, and what's agreed on.
- **player**: the partner's picture is sent as it was drawn (tiles, palettes,
  places in the level), so every transformation works by itself.
- **chat**: what's said, drawn by the window over the game's picture, so it
  isn't in screenshots (`--screenshot`) or save states. `--say N:TEXT` says
  something at frame N.
- **world**: blocks as differences from what both know; coins as so many more
  or fewer; what's saved only ever grows, so it's merged.
- **objects**: see below.

### Who moves an object

Each object is moved by one of the games, its owner: the one that spawned it,
or the last whose player touched it. The other shows a copy. When a player
does something to a copy, their game takes the object over, together with
what belongs to it (all there is in a boss battle), and its *turn* goes up by
one. The higher turn wins; the host wins a tie. So hitting an enemy
always works at once for the player who hits, whatever the delay.

What the partner's using at that moment isn't taken away: a touch is sent to
them to carry out. An object that leaves its owner's reach is released, and
the partner's copy, if there is one, carries on. When one player pauses, goes
elsewhere or is silent for a second, the other's game takes over everything,
except what they've just taken: a key stops the game of whoever takes it for a
moment, and is theirs until it's gone.

### Joining

The host sends a save state. F8 does the same in either direction.

## Testing

`--coop-step LAG` makes each game wait for the other's frame (or the one LAG
frames before, like a slow network), so that two games play the same way
every time. The `coop` test (tests/coop_test.cpp, in the quick tier) plays
pairs of games like that and compares what they end up with. `--poke
N:LABEL=VALUE` changes a byte at frame N, to get somewhere quickly.
