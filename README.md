# melonDS Connectivity

An unofficial all-in-one melonDS build combining local wireless, IR, PocketWalker
and Wii connectivity. Connectivity r4 includes the pinned official development
core `ff972523f8a70e877dd054439876c3c8c6b79197` (2026-11-22), compatibility fixes,
and menu-configured Wii-DS LAN support. The original interface and controls remain.

**[Download Connectivity r4: Windows and macOS](https://github.com/ATEMVEGETA/melonDS-Connectivity/releases/tag/v1.1-connectivity-r4)**

This is an unofficial connectivity release, not an official melonDS release. Windows x64
and native macOS packages are separate downloads. Read the per-platform test
status and use backed-up normal saves rather than older savestates.

- Local IR for Pokemon Black 2 / White 2, including the fix for a stall before saving.
- Pokewalker support with nonblocking PocketWalker connection and an IR settings menu.
- Automatic wireless compatibility for Pokemon Ranger, Relocator, and tested
  event distribution cartridges. Gen4 cartridges use Legacy while the DS is in
  firmware/Download Play, then Ranger mode when the actual Gen4 game runs.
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

The maintainer reports the connection regression tests passing on Windows x64
and Apple Silicon macOS, including Ranger and Relocator. Native Apple Silicon
and Intel packages also passed build/startup, archive, signature and transport
checks. Intel gameplay has not been confirmed. A tester previously confirmed
two-PC Wii-DS LAN with one Dolphin PC and one melonDS PC. Simultaneous DS clients
on several different PCs, all game/region combinations and physical serial
adapters are not certified. No ROMs, firmware, BIOS or saves are supplied.

The release keeps the exact validated executable/app contents. Their internal
title still says **Connectivity Relocator test 2**; these are Release builds with
wireless diagnostics disabled. The r4 tag, checksums and provenance identify the
published files. Read [the radio selection table](CONNECTIVITY.md#automatic-radio-selection)
for defaults, including non-Pokemon games.

The custom [PocketWalker fork](https://github.com/ATEMVEGETA/PocketWalker) supports
`.pwsav` snapshots; the original upstream PocketWalker has different save behavior.
Its new custom Mac build is a separate test candidate, not an already-qualified
replacement for the upstream companion.

This project is not affiliated with the melonDS or Dolphin teams or Nintendo.



**Credits**

Special thanks to the following developers for their work on IR connectivity:
- [Ceravia](https://github.com/Ceravia) — For the original IR implementation in [melonDS-IR](https://github.com/Ceravia/melonDS-IR).
- [DaveuRrr](https://github.com/DaveuRrr) — For further developing and improving the IR implementation in his [melonDS](https://github.com/DaveuRrr/melonDS) fork.
