*This project has been created as part of the 42 curriculum by alehiany.*

# get_next_line

## Description

get_next_line is a C function that reads a file descriptor line by line, returning one line per call including the newline character when present. The function maintains reading state between calls using a static variable and handles edge cases such as empty files, files without a trailing newline, and invalid file descriptors.

## Algorithm

The implementation is split into four functions:

`read_until_new_line` reads from the file descriptor into a buffer of `BUFFER_SIZE` bytes at a time, appending each chunk to a persistent `leftover` string until a newline character is found or EOF is reached. This ensures that even if a newline spans multiple reads, it is never missed.

`extract_new_line` scans the leftover string and extracts everything up to and including the first newline into a new string, which is returned as the current line. This cleanly separates the line to return from the remaining buffered data.

`clean_leftover` trims the returned line from the leftover string, keeping only the content after the first newline for the next call. If nothing remains, it frees the leftover and returns NULL.

`get_next_line` orchestrates the three functions above. The only difference between the mandatory and bonus versions is how the static variable is declared (a single pointer in the mandatory, and an array indexed by fd in the bonus, allowing multiple file descriptors to be tracked independently.)

This approach was chosen because it is simple, predictable, and easy to reason about, each function has a single clear responsibility, and memory ownership is explicit at every step.

## Files

| File | Description |
|---|---|
| `get_next_line.h` | Header for the mandatory part |
| `get_next_line.c` | Mandatory implementation |
| `get_next_line_utils.c` | Helper functions for the mandatory part |
| `get_next_line_bonus.h` | Header for the bonus part |
| `get_next_line_bonus.c` | Bonus implementation — supports multiple file descriptors |
| `get_next_line_utils_bonus.c` | Helper functions for the bonus part |

The bonus part replaces `static char *leftover` with `static char *leftover[OPEN_MAX]`, an array indexed by file descriptor, so each fd maintains its own independent reading state.

## Instructions

### Compilation

```bash
# Mandatory
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c -o gnl

# Bonus
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c -o gnl_bonus

# Test with different buffer sizes
gcc -D BUFFER_SIZE=1 ...    # stress test: one byte at a time
gcc -D BUFFER_SIZE=9999 ... # larger than file
```

### Usage

```c
#include "get_next_line.h" // or get_next_line_bonus.h for bonus
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

### Memory check

```bash
valgrind --leak-check=full --track-origins=yes ./gnl
valgrind --leak-check=full --track-origins=yes ./gnl_bonus
```

## Resources

- [Linux man page — read(2)](https://man7.org/linux/man-pages/man2/read.2.html)
- [Linux man page — open(2)](https://man7.org/linux/man-pages/man2/open.2.html)
- [File descriptors explained](https://medium.com/@tharinduimalka915/linux-file-descriptors-ec945fd36893)
- [Static variables in C](https://www.geeksforgeeks.org/c/static-variables-in-c/)

### AI usage

AI was used during this project for:

- **Debugging** — identifying memory leaks and uninitialized value errors reported by valgrind, and understanding their root causes
- **Code review** — verifying correctness of edge case handling such as EOF without newline, invalid fd, and malloc failures
- **Bonus design** — discussing the `static char *leftover[OPEN_MAX]` approach for managing multiple file descriptors
- **README** — drafting and structuring this file according to the 42 requirements
