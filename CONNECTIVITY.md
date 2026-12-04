# melonDS Connectivity r4: Automatic Radio Compatibility

Connectivity r2 merged with official melonDS development commit
`ff972523f8a70e877dd054439876c3c8c6b79197` (2026-11-22).
Downloads are available on the [r4 release](https://github.com/ATEMVEGETA/melonDS-Connectivity/releases/tag/v1.1-connectivity-r4).
This is a separate connectivity build, not an official melonDS release.
The Windows x64 build uses the normal melonDS interface and controls.
Native Mac packages are separate downloads; see the platform test status below.
For step-by-step PocketWalker, local B2/W2 and TCP IR instructions, read
[IR-SETUP.md](IR-SETUP.md). Wii-DS LAN setup is in [WII-DS-LAN.md](WII-DS-LAN.md).

## Connections

- Local multiplayer supports up to 100 emulated consoles in one process.
  Use **System > Multiplayer > Launch new instance**. Games still enforce their own player limits.
- Union Room routing keeps simultaneous parent sessions separate, including reused client IDs.
- Radio selection is automatic; see the table below. No launch flags, shortcut
  or compatibility menu is required. ROMs can be opened in either order.
  Both backends carry the RF channel for local multiplayer, including command
  acknowledgments and default replies. Their existing timing behavior is unchanged.
- **Config > IR settings** retains the IR fork's Compatibility, Serial port, TCP and UDP choices.
  Compatibility is local IR between adjacent instances: 1/2, 3/4, and so on.
  UDP uses ENet, not arbitrary raw UDP packets.
- For PocketWalker, select **TCP > Server**, port **8081**, then connect PocketWalker to that port.
  The game can reach its waiting screen before PocketWalker starts; no blocking accept is used.
  Other TCP/ENet peers can use Client with an IPv4 host address and matching port.
- Serial adapters use 115200 baud, 8 data bits, no parity, one stop bit and no flow control.
  Serial timeout/delay controls remain available. Physical serial hardware has not been tested
  with this build; the missing-device and nonblocking paths have been tested.
- **Config > Wifi settings > Connect to Dolphin** matches the Wii-DS-Link interface.
  It defaults off and can be changed while that instance's game is stopped.
  Use the compatible Wii-DS-Link Dolphin build with its **Connect to melonDS** option.
  The bridge includes per-parent identity and the native beacon record-length fix.
  Stock Dolphin does not implement this companion bridge.

## Automatic Radio Selection

Selection uses the ROM header's game code and the console's firmware/game state,
not the ROM filename or the order in which the games were opened.

| Situation | Radio |
| --- | --- |
| The three recognized Pokemon Ranger titles | Ranger/newer |
| Diamond, Pearl, Platinum, HeartGold or SoulSilver running as a cartridge game | Ranger/newer |
| DS firmware/Download Play with one of those Gen4 cartridges inserted | Legacy |
| Black/White, Black 2/White 2 and Event cartridges | Legacy |
| Other or unrecognized games; empty firmware boot | Legacy by default |

The Relocator receiver runs DS Download Play, not the inserted Gen4 cartridge's
game. It therefore selects Legacy to match Black/White. This fixes the previous
cartridge-only selection that could leave the two sides using different radio
implementations. Ranger transfers still use the existing Ranger radio when the
Gen4 receiving game is running. Neither radio's timer logic was changed for r4.

The console chooses its boot/reset profile and re-evaluates selection when the
guest powers an off Wi-Fi module on. An active radio is not switched mid-link;
an established Wii route keeps its current mode. The firmware exception applies
to DS mode, not DSi firmware. Other games use a targeted default policy, not an
automatic search for whichever radio happens to work best.

Legacy describes only the Wi-Fi implementation. The rest of the emulator still
uses the pinned development core. Keep using the normal game connection screens.

## Black 2 / White 2 Stall Fix

The stalled game continued running but waited for a wireless timer interrupt before saving.
Software could rearm the comparator for the current 1024-microsecond interval after the timer
had already checked that interval. The legacy backend now checks for that match when the
comparator is armed and issues IRQ14 if the radio and timer are enabled. Future matches and
the Ranger backend retain their existing behavior. No connection success or save completion
is forced, and guest RAM is not patched.

## Saves and Validation

Normal game save files use the stock save manager. Use separate save copies during validation.
Save names follow the instance slot: slot 1 uses `.sav`, slot 2 uses `.sav.2`, and so on.
The lowest free slot is reused after an instance closes. Opening a different ROM in a window
does not change its slot. If a numbered save does not exist, the emulator can load the plain
`.sav` as a starting point, but writes that window's progress to its numbered file.
Save states carry new connectivity/profile flags; old or incompatible states are rejected.
This includes states for games that previously inherited Ranger but now run under Legacy.
Use normal in-game saves when moving between emulator builds.
The nightly core uses a newer savestate format; do not load 1.1 savestates here.

Automated checks cover 100-instance identities and routing, 50 isolated IR pairs, TCP/ENet
late connection and reconnection, absent PocketWalker/serial peers, backend selection,
80 backend transitions, timer ownership and the Black 2/White 2 timer regression, Wii bridge
lifecycle and native beacon lengths, actual frontend settings, clean-profile startup and shutdown.
The r2 tests also cover Legacy/Ranger beacon delivery and a synthetic guest powering off
followed by ROM reload in the same window and a Ranger-profile cartridge opening second.
The r4 selection fixture additionally covers 40 firmware/game cases with all
five Gen4 titles, Black/White, both opening orders and RF2/RF3. It checks active
radio pinning, power-cycle selection, unchanged Ranger timer behavior and
per-profile savestates. The Windows suite and native suites on both Mac
architectures passed 13 groups; the Windows selection/radio/concurrent-pair
fixtures also passed 50 repetitions each.
The maintainer reports the connection regression tests passing on Windows x64
and an M1 Mac, including Ranger and Relocator. These are not certifications of
every Intel host, game, region or save combination. Intel retail gameplay,
physical serial hardware and Linux gameplay remain unverified.
The zero-save-base NAND cartridge fix keeps distribution ROM banners and code
visible during firmware boot. The nightly reset fix also preserves cartridge bus
ownership on reset. Neither fix changes in-game dates or saves.
A tester confirmed Wii-DS LAN between two PCs: one running Dolphin and one
running melonDS. Several DS computers joining one Dolphin session at once is
implemented and covered by native endpoint/round tests, but not confirmed by
that two-PC test. The native limit remains 15 associated DS clients overall,
and each game can impose a lower player limit. This release does not promise
that every connection is qualified. Preserve save backups and report full
transfers, saves and repeated reconnects, not just discovery.

The executable/app contents are the exact validated Release builds from source
`d0e121ed2f82ccd23fcb36c797460cbb1d2fad02`. Their internal title retains
**Connectivity Relocator test 2**. The r4 source tag adds release documentation
without changing the compiled implementation. Wireless diagnostics are disabled.

## macOS Packages

Transfer the ZIP unopened and extract it, including any inner ZIPs, on the Mac.
Windows extraction can discard executable permissions and framework symlinks.
Keep the surrounding portable folder structure in a writable location. No Qt,
Homebrew or Xcode installation is needed to run packaged apps. Current native
packages require macOS 15 or newer and are ad-hoc signed, not Developer-ID
signed/notarized; use Apple's normal trusted-app approval flow when prompted.
Do not disable Gatekeeper globally. The custom PocketWalker Mac companion is
separate from the older upstream companion and still needs its own real-save
and HGSS tests. See [the IR guide](IR-SETUP.md) before choosing connection modes.

## Credits and Source

- [melonDS team](https://github.com/melonDS-emu/melonDS): emulator and official frontend.
- [Ceravia's IR fork](https://github.com/Ceravia/melonDS-IR) and
  [DaveuRrr's IR fork](https://github.com/DaveuRrr/melonDS): IR support and IR settings UI.
  The imported dialog retains its BarretKlics attribution.
- [Wii-DS-Link](https://github.com/ATEMVEGETA/Wii-DS-Link): paired Wii connection UI and bridge.
- Contributors to this fork supplied the compatibility-radio integration,
  timer fix, 100-instance support and independent multiplayer routing.

Original notices remain in the source. See [LICENSE](LICENSE), the [dependency
notices](licenses), and [RELEASE-BUILD.md](RELEASE-BUILD.md) for matching sources
and the static Windows build recipe. This source adds no Qt SerialPort dependency.
