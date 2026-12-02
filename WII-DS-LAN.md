# Experimental Wii-DS LAN Transport

LAN transport by jetzeto, based on the changes submitted in:
https://github.com/ATEMVEGETA/melonDS-Connectivity/pull/1

Stop the game, then use **Config > Wifi settings > Connect to Dolphin**.
Enter the Dolphin PC's numeric IPv4 in **Dolphin IPv4 address**, then click OK.
This setting is saved per DS instance; no launcher or PowerShell is required.
In Dolphin's **Configuration > Wii**, enable **Connect to melonDS** and list
the DS PCs' addresses, separated by commas, in **melonDS PCs (IPv4)**.

An empty saved address retains the original loopback-only transport.
Only an absent setting falls back to the old `WII_DS_PEER_IPV4` environment value.
Malformed addresses fail closed. Numeric IPv4 unicast addresses only are
supported; hostnames and IPv6 are not resolved.

LAN mode listens on all IPv4 interfaces using the existing UDP port range
7065-7080, accepts discovery only from the configured Dolphin address, and
requires the selected Dolphin source port after discovery. Packet formats
and emulated wireless timing are unchanged. Dolphin must also have matching
LAN transport support and be configured with this melonDS device's address.
The paired multi-PC Dolphin can serve DS clients on different PCs at once,
including matching UDP ports. A LAN-only radio MAC derived from the routed
local IPv4 and listener slot avoids duplicate identities from copied firmware;
the configured firmware MAC and same-PC policy are not edited. The native
15-client association limit and each game's own player limit still apply.

Use a trusted LAN: source filtering is not authentication or encryption.
Allow the programs through the private-network firewall; no external server
or router port forwarding is required. Test with copied game saves.
Dolphin's UDP port is OS-assigned; application firewall rules are preferable
to opening only the DS listener ports.

Related Dolphin implementation: https://github.com/ATEMVEGETA/Dolphin/pull/1

This test candidate merges official melonDS development commit
`ff972523f8a70e877dd054439876c3c8c6b79197` (2026-11-22) into Connectivity r2.
The dual radio backends, B2/W2 comparator fix, 100-instance routing, IR UI and
nonblocking PocketWalker transport are retained. IR cartridge SPI/SRAM handling
is adapted to the upstream cartridge interface. Use normal saves, not old
savestates. The Android-only listener-lifecycle change is not included.
See the [Connectivity r3 beta](https://github.com/ATEMVEGETA/melonDS-Connectivity/releases/tag/v1.1-connectivity-r3).
The maintainer reported local tests working and an external tester confirmed a
two-PC Wii-DS link. Several DS PCs at once and every platform/game combination
are not certified by that result.

During development the first nightly candidate failed manual testing. The repair fixed cartridge-bus
ownership/activity on console reset and retains the prior per-backend IRQ13
power behavior rather than applying the upstream infrastructure power change
to these compatibility radios. Native tests cover the reproduced reset and
power regressions. Later automatic radio-selection and zero-save-base NAND fixes
repaired the Ranger/Event paths, and the maintainer subsequently reported them working.
