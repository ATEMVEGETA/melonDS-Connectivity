# melonDS Connectivity

An unofficial all-in-one melonDS build combining local wireless, IR, PocketWalker
and Wii connectivity. Connectivity r3 includes the pinned official development
core `ff972523f8a70e877dd054439876c3c8c6b79197` (2026-11-22), compatibility fixes,
and menu-configured Wii-DS LAN support. The original interface and controls remain.

**[Download Connectivity r3: Windows and macOS](https://github.com/ATEMVEGETA/melonDS-Connectivity/releases/tag/v1.1-connectivity-r3)**

This is a beta connectivity release, not an official melonDS release. Windows x64
and native macOS packages are separate downloads. Read the per-platform test
status and use backed-up normal saves rather than older savestates.

- Local IR for Pokemon Black 2 / White 2, including the fix for a stall before saving.
- Pokewalker support with nonblocking PocketWalker connection and an IR settings menu.
- Per-game wireless compatibility for Pokemon Ranger, Relocator, and tested event
  distribution cartridges.
- Union Room routing for independent local multiplayer groups and up to 100 local
  instances in one process. Each game still enforces its own player limit.
- Wii connectivity with the matching [Wii-DS-Link Dolphin build](https://github.com/ATEMVEGETA/Wii-DS-Link/releases/tag/v0.2.0-beta.5).
  Stock Dolphin does not implement this bridge. Saved LAN IPv4 fields are available
  in both emulators; no external launcher is required.

**Start here: [PocketWalker and IR setup](IR-SETUP.md).** Use Compatibility in both
DS instances for ordinary same-process B2/W2 IR. Use TCP Server in melonDS and
TCP Client in the external PocketWalker app. These are not interchangeable modes.

See [connection setup and save behavior](CONNECTIVITY.md), [Wii-DS LAN setup](WII-DS-LAN.md), [Windows release build
instructions](RELEASE-BUILD.md), and [the upstream license](LICENSE). Keep backups of
in-game saves when switching builds. Savestates are not interchangeable across radio profiles.

The maintainer reports the repaired local connections working, including Ranger,
Events and B2/W2 IR; same-Mac testing of the earlier LAN RC1 also passed after
extracting the ZIP on the Mac. A tester confirmed two-PC Wii-DS LAN with one
Dolphin PC and one melonDS PC. Simultaneous DS clients on several different PCs,
all game/region combinations, physical serial adapters and updated Intel Mac
gameplay are not certified. Updated Mac packages also have native build/startup,
archive and transport checks. No ROMs, firmware, BIOS or saves are supplied.

The custom [PocketWalker fork](https://github.com/ATEMVEGETA/PocketWalker) supports
`.pwsav` snapshots; the original upstream PocketWalker has different save behavior.
Its new custom Mac build is a separate test candidate, not an already-qualified
replacement for the upstream companion.

This project is not affiliated with the melonDS or Dolphin teams or Nintendo.



**Credits**

Special thanks to the following developers for their work on IR connectivity:
- [Ceravia](https://github.com/Ceravia) — For the original IR implementation in [melonDS-IR](https://github.com/Ceravia/melonDS-IR).
- [DaveuRrr](https://github.com/DaveuRrr) — For further developing and improving the IR implementation in his [melonDS](https://github.com/DaveuRrr/melonDS) fork.
