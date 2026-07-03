*This project has been created as part of the 42 curriculum by alehiany.*

# libft

## Description

libft is a custom C library built from scratch as part of the 42 curriculum. The goal is to reimplement a subset of the C standard library, along with additional utility functions that will be reused throughout the entire 42 cursus.

Writing these functions by hand builds a deep understanding of how standard library functions work under the hood (memory management, string manipulation, linked lists, and type conversion) without relying on libc as a black box.

---

## Library Contents

### Character functions
| Function | Description |
|---|---|
| `ft_isalpha` | Checks if a character is alphabetic |
| `ft_isdigit` | Checks if a character is a digit |
| `ft_isalnum` | Checks if a character is alphanumeric |
| `ft_isascii` | Checks if a character is in the ASCII table |
| `ft_isprint` | Checks if a character is printable |
| `ft_toupper` | Converts a character to uppercase |
| `ft_tolower` | Converts a character to lowercase |

### String functions
| Function | Description |
|---|---|
| `ft_strlen` | Returns the length of a string |
| `ft_strchr` | Finds the first occurrence of a character in a string |
| `ft_strrchr` | Finds the last occurrence of a character in a string |
| `ft_strncmp` | Compares two strings up to n characters |
| `ft_strnstr` | Finds a substring within a string up to n characters |
| `ft_strdup` | Duplicates a string into a new allocation |
| `ft_strlcpy` | Copies a string into a buffer with size limit |
| `ft_strlcat` | Concatenates a string onto a buffer with size limit |
| `ft_strjoin` | Joins two strings into a new allocation |
| `ft_strtrim` | Trims characters from both ends of a string |
| `ft_substr` | Extracts a substring from a string |
| `ft_striteri` | Applies a function to each character with its index |
| `ft_strmapi` | Applies a function to each character, returns new string |
| `ft_split` | Splits a string by a delimiter into an array |

### Memory functions
| Function | Description |
|---|---|
| `ft_memset` | Fills memory with a constant byte |
| `ft_bzero` | Zeroes out a block of memory |
| `ft_memcpy` | Copies memory from source to destination |
| `ft_memmove` | Copies memory safely handling overlapping regions |
| `ft_memchr` | Finds a byte in a block of memory |
| `ft_memcmp` | Compares two blocks of memory |
| `ft_calloc` | Allocates and zeroes memory |

### Conversion functions
| Function | Description |
|---|---|
| `ft_atoi` | Converts a string to an integer |
| `ft_itoa` | Converts an integer to a string |

### Output functions
| Function | Description |
|---|---|
| `ft_putchar_fd` | Writes a character to a file descriptor |
| `ft_putstr_fd` | Writes a string to a file descriptor |
| `ft_putendl_fd` | Writes a string followed by a newline to a file descriptor |
| `ft_putnbr_fd` | Writes an integer to a file descriptor |

### Linked list functions
| Function | Description |
|---|---|
| `ft_lstnew` | Creates a new list node |
| `ft_lstadd_front` | Adds a node at the front of the list |
| `ft_lstadd_back` | Adds a node at the back of the list |
| `ft_lstsize` | Returns the number of nodes in a list |
| `ft_lstlast` | Returns the last node of a list |
| `ft_lstdelone` | Deletes a single node |
| `ft_lstclear` | Deletes and frees an entire list |
| `ft_lstiter` | Applies a function to each node's content |
| `ft_lstmap` | Applies a function to each node, returns a new list |

---

## Instructions

### Compilation

Clone the repository and run:

```bash
git clone <repo_url>
cd libft
make
```

This produces `libft.a` the static library.

### Usage in another project

Copy `libft.a` and `libft.h` into your project, then compile with:

```bash
gcc your_file.c -L. -lft -o your_program
```

### Makefile targets

| Target | Action |
|---|---|
| `make` | Builds `libft.a` |
| `make clean` | Removes object files |
| `make fclean` | Removes object files and `libft.a` |
| `make re` | Rebuilds everything from scratch |

---

## Resources

- `man` pages

### AI usage

AI tools were used throughout this project as a learning and review tool:

- **Code review**: each function was reviewed for correctness and memory safety
- **Test writing**: Criterion unit tests were written with AI assistance, covering edge cases and categories of behavior
- **Concept explanation**: topics like memory segments, file descriptors, static libraries, and the compilation pipeline were explored through conversation

AI was not used to write the library functions themselves. All implementations were written independently and reviewed with AI after the fact.
