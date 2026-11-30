# Experimental Wii-DS LAN Transport

LAN transport by jetzeto, based on the changes submitted in:
https://github.com/ATEMVEGETA/melonDS-Connectivity/pull/1

Enable the existing Wii-DS connectivity setting and set `WII_DS_PEER_IPV4`
to the IPv4 address of the PC running a compatible LAN-enabled Dolphin build
before starting melonDS. Restart melonDS after changing it.

An unset or empty value retains the original loopback-only transport.
Malformed addresses fail closed. Numeric IPv4 unicast addresses only are
supported; hostnames and IPv6 are not resolved.

LAN mode listens on all IPv4 interfaces using the existing UDP port range
7065-7080, accepts discovery only from the configured Dolphin address, and
requires the selected Dolphin source port after discovery. Packet formats
and emulated wireless timing are unchanged. Dolphin must also have matching
LAN transport support and be configured with this melonDS device's address.

Use a trusted LAN: source filtering is not authentication or encryption.
Allow the programs through the private-network firewall; no external server
or router port forwarding is required. Test with copied game saves.

Related Dolphin implementation: https://github.com/ATEMVEGETA/Dolphin/pull/1

This test candidate merges official melonDS development commit
`ff972523f8a70e877dd054439876c3c8c6b79197` (2026-11-22) into Connectivity r2.
The dual radio backends, B2/W2 comparator fix, 100-instance routing, IR UI and
nonblocking PocketWalker transport are retained. IR cartridge SPI/SRAM handling
is adapted to the upstream cartridge interface. Use normal saves, not old
savestates. The Android-only listener-lifecycle change is not included.
No GitHub release has been uploaded; local and two-device tests remain required.

The first nightly candidate failed manual testing. Test 2 fixes cartridge-bus
ownership/activity on console reset and retains the prior per-backend IRQ13
power behavior rather than applying the upstream infrastructure power change
to these compatibility radios. Native tests cover the reproduced reset and
power regressions; actual event boot and Ranger transfer remain manual gates.
