*This project has been created as part of the 42 curriculum by alehiany.*

# ft_printf

## Description

`ft_printf` is a partial reimplementation of the C standard library function `printf`. The goal is to understand how variadic functions work, how format strings are parsed, and how output is built character by character without relying on any standard formatting functions.

The implemented conversion specifiers are:

| Specifier | Output |
|-----------|--------|
| `%c` | Single character |
| `%s` | String (prints `(null)` for NULL) |
| `%p` | Pointer address in hexadecimal, prefixed with `0x` (prints `(nil)` for NULL) |
| `%d` / `%i` | Signed decimal integer |
| `%u` | Unsigned decimal integer |
| `%x` | Unsigned hexadecimal integer (lowercase) |
| `%X` | Unsigned hexadecimal integer (uppercase) |
| `%%` | Literal `%` character |

The function returns the total number of characters printed.

## Instructions

### Compilation

Clone the repository and run:

```bash
cd ft_printf
make
```

This produces `libftprintf.a` the static library.

Other targets:

```bash
make clean    # remove object files
make fclean   # remove object files and the library
make re       # fclean + all
```

### Usage

Include the header and link against the library when compiling your own project:

```c
#include "ft_printf.h"
```

```bash
cc -Wall -Wextra -Werror -I. ft_printf.c libftprintf.a -o ft_printf
```

### Example

```c
#include "ft_printf.h"

int main(void)
{
    int n = 42;
    ft_printf("char: %c\n", 'A');
    ft_printf("string: %s\n", "hello");
    ft_printf("int: %d\n", -2147483648);
    ft_printf("unsigned: %u\n", 4294967295u);
    ft_printf("hex: %x / %X\n", 255, 255);
    ft_printf("pointer: %p\n", (void *)&n);
    ft_printf("percent: 100%%\n");
}
```

Output:
```
char: A
string: hello
int: -2147483648
unsigned: 4294967295
hex: ff / FF
pointer: 0x[address]
percent: 100%
```

## Algorithm and Data Structure

### Format string parsing

`ft_printf` iterates through the format string one character at a time. When it encounters a `%` followed by another character, it delegates to `find_specifier`, which reads the next character and dispatches to the appropriate print function. Any non-`%` character is written directly to stdout. A lone trailing `%` at the end of the string is silently ignored, consistent with the undefined behavior of the original `printf` in that case.

No dynamic memory allocation is used at any point. The format string is traversed in a single pass with a pointer, keeping both time and space complexity at O(n) where n is the length of the format string.

### Recursive digit printing

Integer and hexadecimal printing use recursion rather than a buffer or reverse loop. The approach is:

1. If `n >= base`, recurse with `n / base` first.
2. After the recursive call returns, write `n % base`.

This naturally produces digits in the correct left-to-right order without needing to store them in an intermediate array.

`INT_MIN` is handled safely by casting `int` to `long` before negation, avoiding the undefined behavior of negating `-2147483648` as an `int`.

### Error handling

Every `write` call is checked for a `-1` return. Errors propagate back up through the call chain immediately, and `ft_printf` returns `-1` to the caller. `va_end` is always called before returning, even on error, via the comma operator pattern `return (va_end(args), -1)`.

### Why no buffers or structs

The project intentionally avoids a formatting buffer. Each character is written as soon as it is determined. This keeps the implementation simple, easy to reason about, and free of any allocation. The tradeoff is more `write` syscalls, but for the scope of this project that is acceptable.

## Resources

### Documentation

- [printf(3): Linux man page](https://man7.org/linux/man-pages/man3/printf.3.html)
- [stdarg(3): Variadic functions in C](https://man7.org/linux/man-pages/man3/stdarg.3.html)
- [write(2): Linux man page](https://man7.org/linux/man-pages/man2/write.2.html)
- [C standard: variadic functions (cppreference)](https://en.cppreference.com/w/c/variadic)

### Articles and tutorials

- [How printf() in C Has More Meaning and Depth Than I Ever Imagined](https://isaacgraper.medium.com/how-printf-in-c-has-more-meaning-and-depth-than-i-ever-imagined-6f57a6e92e84)
- [Understanding variadic functions in C](https://www.geeksforgeeks.org/c/variadic-functions-in-c/)

### AI usage

AI tools were used during this project for the following:

- **Code review**: verifying that each helper function didn't miss any edge case.
- **README**: drafting and structuring this file according to the 42 requirements.

AI was not used to write the implementation itself. All code was written manually and reviewed with AI assistance after the fact.
