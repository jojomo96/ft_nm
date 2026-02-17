# ft_nm (init scaffold)

This repository is an **initial project setup** for the 42 `ft_nm` subject.
It compiles, maps ELF files safely, validates ELF identity/class, and provides a clean structure to implement full `nm` behavior.

## Current status

- ✅ Makefile with usual rules (`all`, `clean`, `fclean`, `re`)
- ✅ Program name: `ft_nm`
- ✅ Linux-friendly `mmap`-based file handling
- ✅ Minimal ELF validation (`ELF32` / `ELF64`, little-endian)
- ✅ Error handling helpers (stderr)
- ✅ `libft` configured as git submodule and integrated into make lifecycle
- 🚧 Symbol extraction/sorting/formatting: TODO

## Tree

```
.
├── .gitmodules
├── Makefile
├── include/
│   └── ft_nm.h
├── src/
│   ├── core/
│   │   └── nm.c
│   ├── elf/
│   │   ├── elf_ident.c
│   │   └── memory_map.c
│   ├── io/
│   │   ├── puthex.c
│   │   └── putstr_fd.c
│   ├── sort/
│   └── utils/
│       └── error.c
└── README.md
```

## Build

```bash
make
```

`make` will:
1. run `git submodule update --init --recursive`,
2. build `libft`,
3. build and link `ft_nm` with `libft.a`.

## Extra helper target

```bash
make submodule
```

Use this to only run `git submodule update --init --recursive`.

## Run

```bash
./ft_nm /bin/ls
./ft_nm file.o
./ft_nm libfoo.so
```

## Next implementation steps

1. Parse ELF headers + section headers with strict bounds checks.
2. Resolve symbol and string tables (`.symtab/.strtab`, fallback `.dynsym/.dynstr`).
3. Build symbol view and classify symbol types like `nm`.
4. Sort exactly like `nm` default mode.
5. Print addresses + type + names with exact formatting.
6. Compare against system `nm` on many binaries and malformed files.
