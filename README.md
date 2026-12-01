*This project has been created as part of the 42 curriculum by yel-bour.*

# get_next_line

## Description

**get_next_line** is a 42 School project written in C. Its goal is to implement a function that reads a file descriptor one line at a time.

The function returns one line per call, including the newline character (`\n`) when it is present. It preserves the remaining data between calls so that the next call can continue reading from where the previous one stopped.

The project introduces several important concepts in C:

- Static variables and persistent data.
- File descriptors and the `read()` system call.
- Dynamic memory allocation and memory management.
- String manipulation.
- Handling end-of-file and errors.
- Reading from multiple file descriptors.

## Features

### Mandatory part

- Reads one line at a time from a file descriptor.
- Supports lines ending with `\n`.
- Handles a final line without a newline.
- Works with regular files and standard input.
- Supports different `BUFFER_SIZE` values.
- Returns `NULL` when there is nothing left to read or when an error occurs.

### Bonus part

- Supports reading from multiple file descriptors simultaneously.
- Maintains an independent static stash for each file descriptor.
- Allows switching between file descriptors without losing unread data.
- Preserves the reading position of each file descriptor independently.

## Project Structure

```text
get_next_line/
│
├── get_next_line.c
├── get_next_line.h
├── get_next_line_utils.c
│
├── get_next_line_bonus.c
├── get_next_line_bonus.h
├── get_next_line_utils_bonus.c
│
└── README.md
```

## Instructions

### Requirements

- A C compiler such as `cc` or `gcc`.
- `make` (optional).
- A Unix-like operating system.

### Compilation — Mandatory

Compile the mandatory implementation:

```bash
cc -Wall -Wextra -Werror \
get_next_line.c get_next_line_utils.c \
main.c -o gnl
```

Run the program:

```bash
./gnl
```

### Compilation — Bonus

Compile the bonus implementation separately:

```bash
cc -Wall -Wextra -Werror \
get_next_line_bonus.c get_next_line_utils_bonus.c \
main_bonus.c -o gnl_bonus
```

Run the program:

```bash
./gnl_bonus
```

**Important:** Do not compile the mandatory and bonus implementations together. Both define the same `get_next_line()` function.

### Changing BUFFER_SIZE

The buffer size can be defined at compilation time:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

You can replace `1` with another positive value, for example:

```bash
-D BUFFER_SIZE=42
-D BUFFER_SIZE=1024
-D BUFFER_SIZE=10000
```

If `BUFFER_SIZE` is not specified, the header defines a default value of `42`.

## Function Prototype

```c
char *get_next_line(int fd);
```

**Parameter:**

- `fd`: The file descriptor to read from.

**Return value:**

- A dynamically allocated string containing the next line, including `\n` when present.
- `NULL` when EOF is reached and no data remains, or when an error occurs.

The caller is responsible for freeing the returned string.

## Algorithm

### Mandatory implementation

The mandatory implementation uses a static character pointer called `stash` to preserve unread data between function calls.

The algorithm follows these steps:

1. **Validate the file descriptor:** Check that the descriptor and `BUFFER_SIZE` are valid.
2. **Initialize the stash:** Allocate an empty string if no stash exists yet.
3. **Read data:** Allocate a temporary buffer and use `read()` to read chunks from the file descriptor.
4. **Append data:** Append each chunk to the stash until a newline is found or EOF is reached.
5. **Extract the line:** Allocate a new string containing the first line from the stash.
6. **Update the stash:** Remove the extracted line and preserve the remaining characters for the next call.
7. **Return the line:** Return the allocated line to the caller.

### Bonus implementation

The bonus implementation extends the mandatory algorithm to support multiple file descriptors simultaneously.

Instead of using one static pointer, it uses an array of static pointers:

```c
static char *stash[1024];
```

Each file descriptor has its own stash:

- `stash[fd]` stores the unread data associated with that descriptor.
- Reading from one descriptor does not overwrite the data stored for another descriptor.
- Each call extracts one line and updates only the corresponding stash.

The implementation checks that the file descriptor is within the supported array range.

## Memory Management

Dynamic memory allocation is used to store:

- The temporary reading buffer.
- The accumulated stash.
- The extracted line.
- The remaining data after extracting a line.

Allocated memory is released when it is no longer needed.

The implementation uses `free()` to avoid memory leaks and handles allocation and reading errors by cleaning up allocated resources.

## Testing

The mandatory implementation was tested with different buffer sizes and several input conditions.

### Test cases

| Test case | Description |
|---|---|
| Empty file | Reading an empty file |
| Single line | File containing one line |
| Multiple lines | Reading several lines |
| No final newline | Reading the last line without `\n` |
| Newline only | File containing only `\n` |
| Consecutive newlines | Handling empty lines |
| CRLF | Preserving `\r\n` |
| Long line | Reading a line larger than the buffer |
| Invalid descriptor | Handling a negative file descriptor |
| Closed descriptor | Handling an invalid or closed descriptor |
| Standard input | Reading from a pipe |

### Mandatory test results

The custom test suite passed all 12 tests for each of these buffer sizes:

| BUFFER_SIZE | Result |
|---:|---:|
| 1 | 12/12 |
| 42 | 12/12 |
| 9999 | 12/12 |
| 10000000 | 12/12 |
| **Total** | **48/48** |

### Memory leak verification

The mandatory implementation was checked using Valgrind:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./gnl_test
```

Result:

- 0 bytes in use at exit.
- 105 allocations and 105 frees.
- No memory leaks.
- 0 errors.

Bonus multi-file-descriptor tests should be run separately to verify the bonus implementation.

## Resources

### Documentation

- [42 School](https://www.42.fr/)
- [Linux read() manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [Linux malloc() manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Linux free() manual](https://man7.org/linux/man-pages/man3/free.3.html)
- [C Programming Language — cppreference](https://en.cppreference.com/w/c.html)

### AI Usage

AI tools were used as supplementary learning resources during this project.

They helped with:
- Understanding static variables and file descriptors.
- Clarifying memory allocation and memory management.
- Reviewing algorithmic logic and potential edge cases.
- Understanding compiler and debugging errors.
- Improving the README documentation.

The implementation, testing, debugging, and final verification were performed by the student.
