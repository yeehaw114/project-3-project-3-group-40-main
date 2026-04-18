# Copilot Instructions

- This repository is a FAT32 user-space filesystem utility skeleton. The current code is limited to CLI input parsing, but the intended project is a shell-like FAT32 image explorer.
- Build and run with the provided Makefile:
  - `make` builds `bin/filesys`
  - `make run` executes the program
  - `make clean` removes object files and executable

- Current implementation points:
  - `src/lexer.c` contains the interactive loop and tokenizer.
  - `get_input()` reads stdin in repeated `fgets(..., 5, stdin)` chunks.
  - `get_tokens()` splits input on spaces using `strtok`.
  - Parsed tokens are stored in a growable `tokenlist` with `items` and `size`.
  - All dynamically allocated buffers should be freed after use.

- `include/lexer.h` defines the public lexer API. Keep the header and implementation consistent.
  - `char *get_input(void);`
  - `tokenlist *get_tokens(char *input);`
  - `tokenlist *new_tokenlist(void);`
  - `void add_token(tokenlist *tokens, char *item);`
  - `void free_tokens(tokenlist *tokens);`

- Project goals and expected structure:
  - The executable should be invoked as `./filesys [FAT32 ISO]`.
  - The program should open and parse the FAT32 image file, returning an error if the image cannot be read.
  - After successful mount, present a shell prompt in the form `[IMAGE_NAME]/[PATH_IN_IMAGE]/>`.
  - Commands should be implemented as separate functions for modularity.
  - At minimum implement `info` and `exit` commands now; later commands should follow the same command/function pattern.

- Required FAT32 behavior for this project:
  - `info` parses the boot sector and prints fields one per line.
  - Required fields: root cluster position, bytes per sector, sectors per cluster, total clusters in data region, FAT entry count, image size in bytes.
  - `exit` safely frees resources and closes the program.
  - Preserve the image integrity on any invalid command or error.

- Conventions to follow:
  - Source code belongs in `src/`.
  - Public headers belong in `include/`.
  - The Makefile creates `obj/` and `bin/`.
  - Code compiles with `gcc -g -Wall -std=c99`.
  - Do not rely on `README.md` content, as it is placeholder.

> If you add FAT32 parsing, keep the CLI/tokenizer pattern and update `include/lexer.h` or add new headers for the file-system module as needed.
