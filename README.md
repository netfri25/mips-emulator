# mipsel emulator
small emulator for raw binaries encoded in a subset of MIPS I in little endian (mipsel 32 bit).

to view a list of all supported instructions, [open this file](./src/instruction.h)

### important notes
 - float are not supported (and may never be.)
 - syscalls are not implemented yet
 - implements branch delay slot, but does **not** implement load delay slot
 - no exceptions

### "should I use this?"
no

### Why?
I'm bored
