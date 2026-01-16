*This project has been created as part of the 42 curriculum by iazzouzi.*

# get_next_line

## What is get_next_line?

**get_next_line** is a 42 project that implements a function capable of reading a file descriptor **one line at a time**.
Each call returns the next line (including the trailing `\n` when present), until EOF.

It’s a practical deep dive into:

- buffered I/O with `read(2)`
- static storage and stateful functions
- dynamic allocation and ownership
- carefully handling partial reads, newlines, and EOF

---

## At a glance

- **Function:** `char *get_next_line(int fd);`
- **Header:** `get_next_line.h`
- **Return:** next line (malloc’d) or `NULL` on EOF/error
- **Config:** `BUFFER_SIZE` (compile-time, default is `69` in this repo)
- **Bonus:** multi-FD support via `get_next_line_bonus.*`

---

## Behavior

- Returns a line **including** the newline character `\n` if a newline was read.
- If the file ends without a trailing newline, the last returned line contains the remaining characters.
- On EOF (and nothing left to return), it returns `NULL`.
- On invalid `fd` or when `BUFFER_SIZE == 0`, it returns `NULL`.
- On `read` error, it frees internal state and returns `NULL`.

Memory rule:
- The returned string is allocated; **the caller must `free()` it**.

---

## How it works (high level)

This implementation maintains a persistent buffer between calls:

1. **Read until newline or EOF**
   - `read_to_line()` appends chunks of size `BUFFER_SIZE` to a saved string until a `\n` is found or `read` stops.
2. **Split**
   - `csubstr1()` extracts the line to return (up to and including `\n` when present).
   - `csubstr2()` keeps the remainder for the next call.

This keeps `get_next_line()` simple: read → split → return.

---

## Build / compile

There is no Makefile in this directory, so you compile it directly.

### Mandatory version

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
	get_next_line.c get_next_line_utils.c \
	-I. -c
```

### Bonus version (multiple file descriptors)

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
	get_next_line_bonus.c get_next_line_utils_bonus.c \
	-I. -c
```

---

## Bonus

The bonus version supports reading from multiple file descriptors without losing state by storing one buffer per `fd`:

- `static char *line[1024];`

This allows interleaving calls like:

- `get_next_line(fd1)`
- `get_next_line(fd2)`
- `get_next_line(fd1)`

and still getting the correct next line from each.

---

## Example

```c
#include "get_next_line.h"
#include <fcntl.h>

int main(void)
{
	int fd = open("file.txt", O_RDONLY);
	char *line;

	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)) != NULL)
	{
		/* use line */
		free(line);
	}
	close(fd);
	return (0);
}
```

Compile example:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c \
	get_next_line.c get_next_line_utils.c -I. && ./a.out
```
