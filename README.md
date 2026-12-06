# diaulos
PC port of an of the Sequel of a 3D Monster Battling Simulator, with transfer pak support and enhancements.

## Enhancements

- **Order queueing** ([spec](https://github.com/team-hippodrome/hippodrome-utils/blob/main/docs/specs/ORDER_QUEUEING.md)):
  in a battle against the COM, press Z while the turn plays out to open your command menu. A shows your moves and B
  your party; pick with the same buttons as the real menus (C buttons for moves; C-Left, C-Up, C-Right for a party of
  three; B, C-Left, C-Up, A, C-Down, C-Right for more). L goes back a step and Z closes the menu and drops the order.
  The queued order is entered by itself as soon as your next command menu takes input; Z during those first frames
  takes it back. It is dropped if the menu was left open on a list when the turn ended, or if the order can no longer
  be given (the Pokémon fainted or was switched out, no PP left, disabled, locked into a move, trapped).
