# Storage

## Current ownership model

The PC platform creates file-backed storage objects:

- `saves/internal.eeprom`
- `saves/cartridge.eeprom`

The product design in `plans.txt` assigns internal EEPROM/player data and
cartridge EEPROM/pet data to separate roles. Treat that as intended ownership,
and trace current code before changing serialization or ownership.

## PC implementation

PC storage is implemented by `drivers/storage/pc/StorageFile.*`. Relative save
paths assume the application is run from `cheetoPet-V2/`.

Exact address layout, serialization format, capacity checks, cartridge-presence
behavior, and corruption handling are not documented centrally yet. When
changing a storage API or format, first read the implementation and callers,
then document:

- byte offsets/layout
- capacity and file-size assumptions
- initialization for missing/erased media
- corruption/checksum/version behavior
- migration strategy
- internal versus cartridge ownership

Do not infer or invent persistence guarantees from an incomplete call surface.

