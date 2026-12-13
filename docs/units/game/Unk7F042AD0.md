# Unit notes: `game/Unk7F042AD0.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F042AD0.cpp (0x7F042AD0-0x7F044684): ASoundBank, the sound bank loader

<!-- archive: L12630-L12630 -->
- `ASoundBank` (`include/game/ASoundBank.h`, 0x34 bytes, abstract, vtable at 0x30): a bank is one "Bank_<name>.trb" file under the sound path `lbl_80195740`. Members: name 0x0, path 0x4 (sound path + the file's "path" property), extension 0x8, `m_iStream` 0xC (1 only for the stream subclass), the entries 0x10 (`new (g_pUnk800E86D0[1]) ASoundBankEntry[n]`, the sound memory block), the FMOD bank file 0x14, and the name-to-index `T2Map<TPString8, TINT>` at 0x18 (allocator `lbl_800E86E4`). All banks are in the static map `lbl_800E8F3C` (name to bank); `lbl_800E8F30` is a static empty `TString8`, the default extension. Vtable: `LoadSounds`, `UnloadSounds` (pure), `GetHandle(index, unk)` (base: the entry's handle), `Release(index)` (empty), destructor.

<!-- archive: L12631-L12631 -->
- `ASoundBankEntry` (0x18): flags (1 memory, 2 stream, 4 file found, 8 loaded), name, frequency (default 0x5622), length, handle, index (-1). The "Wave" properties of the bank fill them (`ReadEntries`, `fn_7F043B1C`; a name starting with "phr_ss" gets flags 1).

<!-- archive: L12632-L12632 -->
- `LoadBank` (`fn_7F042E44`) reads the symbol "Main", the first property is the bank (its sub name is the bank name), the properties "library" ("FMOD"), "type" ("Dir", "File" or "Stream"), "path" and "extension" pick the subclass in `Create` (`fn_7F043914`). `GetString8()` (not the `const TString8 *` conversion) gives the original's branch polarity in `LoadBank`; the conversion is right in `ReadEntries`.

<!-- archive: L12633-L12633 -->
- Verified: everything but two functions: `LoadBank` (1 instruction: ProDG threads a jump to the empty-string case after the store of the local `TPString8` for the bank name, the original reloads) and `ReadEntries` (the original's iterator for the "Wave" loop has a stack slot before the vector's, 0x28; every attempt (declaration order, helper struct with a constructor, `for`, address taken early) puts it after the loop's locals, so the frame is 8 bytes smaller; the instructions are the same otherwise). The template instances (`T2Map` insert/remove/begin/end/ctor/dtor, the tree's insert, `T2DynamicVector<ASoundBankEntry>::Append` (placement-new copy: `fn_7F0443F0`), `Clear`) verify under their mangled names.

## game/Unk7F042AD0 (ASoundBank, .rodata counted)

<!-- archive: L21325-L21329 -->
- `.rodata` 0x8004A230-0x8004A330 (no header strings). An unread `""`
  between LoadBank's "Main" and Create's "FMOD" (stand-in between the two);
  `_vt.t15T2DynamicVector1Z15ASoundBankEntry` (0x8004A2E0, this unit has
  its destructor) and `_vt.10ASoundBank` (0x8004A2F8) named.

