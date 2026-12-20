*This project has been created as part of the 42 curriculum by fsewad.*

# get_next_line

## Description

`get_next_line` is a C function that reads a file descriptor **one line at a time**.
Each call to `get_next_line(fd)` returns the next line, including the terminating `\n` (except for the last line if the file does not end with one). When there is nothing left to read, or an error occurs, it returns `NULL`.

The goal of the project is to learn about **static variables**, **file descriptors**, `read()`, and **dynamic memory management** in C.

```c
char *get_next_line(int fd);
```

### Files

| File | Content |
|---|---|
| `get_next_line.c` | Main logic (`get_next_line` and its helpers) |
| `get_next_line_utils.c` | Utility functions (`stlen`, `stchr`, `stdup`, `join`, `mcpy`) |
| `get_next_line.h` | Prototypes and the default `BUFFER_SIZE` |

Allowed external functions: `read`, `malloc`, `free`.

## Instructions

### Compilation

The buffer size can be set at compile time with `-D BUFFER_SIZE=n`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

If the flag is not given, a default value of `4` is used (defined in `get_next_line.h`).

### Usage example

```c
#include "get_next_line.h"

int main(void)
{
	int		fd;
	char	*line;

	fd = open("text.txt", O_RDONLY);
	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

It also works with the standard input (`fd = 0`).

## Algorithm

The function uses one **static variable**, `stash`, which keeps the characters that were read from the file descriptor but not yet returned. It survives between calls, which is what lets the function "remember" where it stopped.

Each call works in four steps:

1. **Read and stash** (`read_and_stash`): read `BUFFER_SIZE` bytes at a time with `read()` and append them to `stash`, until `stash` contains a `\n` or the end of the file is reached.
2. **Check for the end**: if `stash` is empty, there is nothing left to return, so it is freed, set to `NULL`, and the function returns `NULL`.
3. **Extract the line** (`exl_line`): copy everything from the start of `stash` up to and including the first `\n` into a new string.
4. **Clean the stash** (`clean_st`): keep only what comes after the `\n`, free the old `stash`, and save the remainder for the next call.

### Why this algorithm?

- **Reads as little as possible**: it stops reading as soon as a `\n` is found, so the whole file is never loaded in memory, as the subject requires.
- **Works with any `BUFFER_SIZE`**: with `1` it reads byte by byte, with a huge value it reads everything in one `read()`. The leftover is always kept in `stash`, so no data is lost.
- **Simple and safe memory handling**: the buffer is allocated with `BUFFER_SIZE + 1` to leave room for the terminating `'\0'`, and every allocated string is freed once it is no longer needed (including on read errors).
- **Handles edge cases**: empty file, file without a trailing `\n`, empty lines, invalid `fd`, and read errors.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [Static variables in C (GeeksforGeeks)](https://www.geeksforgeeks.org/static-variables-in-c/)
- [File descriptors (Wikipedia)](https://en.wikipedia.org/wiki/File_descriptor)
- 42 subject: *Get Next Line*

### Use of AI

AI was used only as a reviewer and tester: to point out bugs (such as the `size_t` / `-1` comparison, the use-after-free after a read error, and the missing `NULL` return at end of file), to run test cases with different `BUFFER_SIZE` values, and to explain concepts. I fixed the issues and understood the changes myself.