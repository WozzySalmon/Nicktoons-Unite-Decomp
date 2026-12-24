# Unit notes: `game/AEntityHash.cpp`

The world entities' spatial hash (OpenToshi's `AEntityHash`, de Blob), with this
engine's 4096 cells, 1024 refs and 501 result pointers. It is built from the
engine's own classes: a cell and the root are a `TNodeList<AEntityHashRef>`, the
pool at 0x40 is a `T2ObjectPool<AEntityHashRef, 1024>`. With hand-written
stand-ins for them the constructor's row loop and both queries never matched.

Left: `FindNearEntity` matches in all 138 instructions but the frame is 16 bytes
short at the bottom (0x8). It is argument space: `vPos` has to stay the frame's
first variable, so an unused local before it doesn't work. A compiled-out call of
11 or 12 argument words reproduces it (any such call, anywhere in the function);
nothing shows which one it was, no string is left in `.rodata`.

The unit's vtables: AEntityHash (0x80053C88), the pool, AExcludeEntityCallback, then
AEntityHashCallback's (one `__pure_virtual` slot).
