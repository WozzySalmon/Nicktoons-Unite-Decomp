#!/usr/bin/env python3
"""Join main.dol and vmtext.bin into one DOL, or split such a DOL back.

Nicktoons Unite keeps most of its code outside main.dol, in files/vmtext.bin.
At startup, main.dol uses Nintendo's VM library (virtual memory backed by ARAM)
to map that file at 0x7F004000. The build tools expect one executable, so the
build works on a "combined" DOL that also holds vmtext.bin.

vmtext.bin goes in as three sections, because it ends with GCC's constructor
and destructor lists, which are data (pointers to functions), not code:
  0x7F004000  code         -> text section (.vmtext)
  0x7F314920  ctor list    -> data section (.ctors): -1, 568 pointers, 0, padding
  0x7F315220  dtor list    -> data section (.dtors): -1, 538 pointers, 0, padding

Both commands write DOLs in the same plain layout as the retail main.dol:
a 0x100-byte header, then every section in header-slot order with no gaps.
So `split` gives back the retail main.dol byte for byte.

Usage:
  vmdol.py merge MAIN_DOL VMTEXT_BIN OUT_DOL
  vmdol.py split COMBINED_DOL OUT_MAIN_DOL OUT_VMTEXT_BIN
"""
import struct
import sys

VM_ADDRESS = 0x7F004000
VM_END = 0x80000000  # everything from VM_ADDRESS up to main.dol's sections
CTORS_ADDRESS = 0x7F314920
DTORS_ADDRESS = 0x7F315220
TEXT_SLOTS = 7
SLOTS = 18  # 7 text + 11 data


def read_dol(data):
    offsets = struct.unpack(">18I", data[0x00:0x48])
    addrs = struct.unpack(">18I", data[0x48:0x90])
    sizes = struct.unpack(">18I", data[0x90:0xD8])
    bss_addr, bss_size, entry = struct.unpack(">3I", data[0xD8:0xE4])
    sections = [None] * SLOTS
    for i in range(SLOTS):
        if sizes[i]:
            sections[i] = (addrs[i], data[offsets[i] : offsets[i] + sizes[i]])
    return sections, bss_addr, bss_size, entry, data[0xE4:0x100]


def write_dol(sections, bss_addr, bss_size, entry, header_tail):
    offsets, addrs, sizes = [0] * SLOTS, [0] * SLOTS, [0] * SLOTS
    body = bytearray()
    pos = 0x100
    for i, section in enumerate(sections):
        if section is None:
            continue
        addr, contents = section
        offsets[i], addrs[i], sizes[i] = pos, addr, len(contents)
        body += contents
        pos += len(contents)
    header = struct.pack(">18I18I18I3I", *offsets, *addrs, *sizes, bss_addr, bss_size, entry)
    return header + header_tail + bytes(body)


def is_vm(section):
    return section is not None and VM_ADDRESS <= section[0] < VM_END


def merge(main_path, vmtext_path, out_path):
    sections, bss_addr, bss_size, entry, tail = read_dol(open(main_path, "rb").read())
    vmtext = open(vmtext_path, "rb").read()
    if any(is_vm(s) for s in sections):
        sys.exit(f"{main_path} already has a section at {VM_ADDRESS:#x} or above")

    def at(addr):
        return addr - VM_ADDRESS

    for addr in (CTORS_ADDRESS, DTORS_ADDRESS):
        if vmtext[at(addr) : at(addr) + 4] != b"\xff\xff\xff\xff":
            sys.exit(f"{vmtext_path}: no -1 list head at {addr:#x}; not the expected file?")
    pieces = [
        (TEXT_SLOTS, (VM_ADDRESS, vmtext[: at(CTORS_ADDRESS)])),
        (SLOTS, (CTORS_ADDRESS, vmtext[at(CTORS_ADDRESS) : at(DTORS_ADDRESS)])),
        (SLOTS, (DTORS_ADDRESS, vmtext[at(DTORS_ADDRESS) :])),
    ]
    for limit, piece in pieces:
        first = 0 if limit == TEXT_SLOTS else TEXT_SLOTS
        free = [i for i in range(first, limit) if sections[i] is None]
        if not free:
            sys.exit(f"{main_path} has no free section slot")
        sections[free[0]] = piece
    open(out_path, "wb").write(write_dol(sections, bss_addr, bss_size, entry, tail))


def split(combined_path, main_out, vmtext_out):
    sections, bss_addr, bss_size, entry, tail = read_dol(open(combined_path, "rb").read())
    vm = sorted((s for s in sections if is_vm(s)), key=lambda s: s[0])
    if not vm or vm[0][0] != VM_ADDRESS:
        sys.exit(f"{combined_path}: no section at {VM_ADDRESS:#x}")
    # Join the VM sections back into one file. They must not overlap; any gap
    # between them is alignment padding, which is zeros in the retail file.
    vmtext = bytearray()
    for addr, contents in vm:
        if addr < VM_ADDRESS + len(vmtext):
            sys.exit(f"{combined_path}: VM sections overlap at {addr:#x}")
        vmtext += bytes(addr - VM_ADDRESS - len(vmtext)) + contents
    # Keep the slot order of the retail DOL: text and data sections each packed
    # from their first slot, in address order.
    rest = [s for s in sections if s is not None and not is_vm(s)]
    text = sorted((s for i, s in enumerate(sections) if s in rest and i < TEXT_SLOTS), key=lambda s: s[0])
    data = sorted((s for i, s in enumerate(sections) if s in rest and i >= TEXT_SLOTS), key=lambda s: s[0])
    sections = text + [None] * (TEXT_SLOTS - len(text)) + data + [None] * (SLOTS - TEXT_SLOTS - len(data))
    open(main_out, "wb").write(write_dol(sections, bss_addr, bss_size, entry, tail))
    open(vmtext_out, "wb").write(vmtext)


if __name__ == "__main__":
    if len(sys.argv) == 5 and sys.argv[1] == "merge":
        merge(*sys.argv[2:])
    elif len(sys.argv) == 5 and sys.argv[1] == "split":
        split(*sys.argv[2:])
    else:
        sys.exit(__doc__)
