# PocketWalker and IR Setup

Open **Config > IR settings** in the particular melonDS window you want to use.
IR settings are per instance. Wii connection settings under **Wifi settings** and
DS Wi-Fi **Host/Join LAN game** do not configure IR.

| Connection | melonDS setting | Other side |
| --- | --- | --- |
| B2/W2 in two DS windows of the same melonDS process | Compatibility in BOTH windows | Adjacent instance slots: 1/2, 3/4, etc. |
| HGSS to the external PocketWalker app | TCP, Server, listening port 8081 | PocketWalker Settings > IR: Client, host 127.0.0.1, port 8081 |
| DS-to-DS IR in separate processes/computers | TCP Server on one DS | TCP Client on the other DS, server IPv4 and matching host port |
| ENet IR between compatible DS peers | UDP on both sides, one Server and one Client | Matching port and server IPv4; this is ENet, not raw UDP |

## Black 2 / White 2 on One Computer

1. Start one melonDS process, open a game, then use **System > Multiplayer >
   Launch new instance** for its partner. Open the other game in that window.
2. Select **Compatibility** in **Config > IR settings** in BOTH windows, then OK.
   For additional independent pairs, use slots 3/4, 5/6 and so on.
3. Use the games' normal infrared connection feature. Allow both games to keep
   running when focus changes. Start testing at normal speed.
4. Complete the operation and normal in-game saves in both games. A successful
   discovery alone does not confirm the whole transfer/save flow.

Compatibility is an in-process IR bus. Two separately launched melonDS processes
do not share that bus, even on the same PC. Use the TCP setup below for that case.
Normal Union Room/wireless features use DS Wi-Fi, not this IR transport.

## HGSS and PocketWalker

1. In the HGSS melonDS window, choose **TCP**, **Server**, listening port **8081**.
   Click OK. Use TCP, not Compatibility or UDP, for this external app.
2. In PocketWalker, open **Settings > IR**. Choose **Client**, host **127.0.0.1**,
   port **8081**, then OK. PocketWalker requires an emulation reset/reopen for
   changed IR settings to take effect; save and close normally first.
3. Open your own ROM and a COPY of the correct PocketWalker save. In HGSS, use
   **Connect to Pokewalker** and initiate the operation on the Pokewalker too.
4. The DS can reach its waiting screen before PocketWalker starts. Start the
   companion and connect; an absent companion should not block the DS emulation.

For another computer, replace `127.0.0.1` in PocketWalker with the melonDS server
computer's private IPv4 address. Allow the chosen TCP port in the private-network
firewall. No router forwarding is required. Each independent pair needs its own
server port, such as 8081 for the first pair and 8082 for the next pair.

Never configure both peers as servers on the same address/port. `0.0.0.0` is a
server listening address, not the address a client should connect to.

### Which PocketWalker Save?

- The [ATEMVEGETA custom fork](https://github.com/ATEMVEGETA/PocketWalker) uses
  `.pwsav` snapshots containing EEPROM, emulator state and RTC metadata. Keep the
  matching basename: for `rom.bin`, place `rom.pwsav` beside it, then open the ROM.
- The official [h4lfheart PocketWalker](https://github.com/h4lfheart/pocketwalker)
  currently uses raw EEPROM `.sav` files. Its save behavior is not the custom fork's behavior.
- Renaming a file does not convert it. Do not pass a `.pwsav` through the raw
  **Import Save** command or overwrite the original while testing. Always test a copy.
- The new custom Mac PocketWalker is initially a test build. Report loading,
  saving/RTC and HGSS communication results before treating it as validated.

## TCP Between DS Instances

Use this for separately launched processes or a supported IR operation across a
trusted LAN. Local B2/W2 testing should start with the simpler Compatibility mode.

1. DS A: **TCP > Server**, listening port **8081**.
2. DS B: **TCP > Client**, host IP **127.0.0.1** on the same computer, or DS A's
   private IPv4 on another computer; host port **8081**.
3. Click OK in both dialogs and use the games' IR feature. The client host port
   must match the server's listening port. Only the server needs a listening port.

The TCP transport has automated late-connect and reconnect tests. That is not a
claim that every retail IR game or cross-platform LAN combination has been tested.
UDP/ENet peers must both use the same ENet transport; PocketWalker's TCP client
cannot connect to an ENet listener. Physical serial hardware is a separate mode
and remains unverified.

## macOS and Troubleshooting

- Extract the supplied ZIPs on the Mac, never unpack `.app` bundles on Windows.
  Keep the surrounding portable folders and copy them to a writable location.
- If a connection fails, check BOTH peers' mode, complementary Server/Client
  roles, address and matching port before changing game saves or reinstalling.
- Stop other applications that already own the selected port. Use a fresh port
  for another pair, and restart/reopen PocketWalker after changing its IR settings.
- Keep normal save backups and confirm the correct progress is loaded. Do not
  test a transfer from an unintended New Game or incompatible old savestate.
- Wii-DS LAN is configured separately under the emulators' Wi-Fi/Wii settings;
  see [WII-DS-LAN.md](WII-DS-LAN.md).
