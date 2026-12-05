*This project has been created as part of the 42 curriculum by ohissane.*

# Get Next Line

## Description

**Get Next Line (GNL)** is a C programming project from the 42 curriculum. The goal is to create a function that reads from a file descriptor and returns one line at a time.

The function must preserve the unread content between calls, allowing the caller to retrieve the next line without losing previously buffered data.

This project introduces several important C programming concepts:

- Static variables and persistent data.
- File descriptors and the `read()` system call.
- Dynamic memory allocation and memory management.
- String manipulation and buffer handling.
- Linked lists and data structures (bonus).

## Features

### Mandatory part

- Reads from a file descriptor one line at a time.
- Returns the line including the newline character (`\n`), when present.
- Handles the final line even when it does not end with a newline.
- Preserves unread data between function calls.
- Supports reading from regular files and standard input.
- Uses a configurable `BUFFER_SIZE`.

### Bonus part

- Handles multiple file descriptors simultaneously.
- Maintains independent reading states for different file descriptors.
- Uses only one static variable.
- Uses a linked list to manage each file descriptor and its corresponding stash.
- Supports alternating calls between different file descriptors without mixing their contents.

## Algorithm

### 1. Mandatory implementation

The mandatory implementation uses a persistent static stash to preserve data between calls.

The general process is:

1. **Read:** Allocate a temporary buffer and use `read()` to retrieve up to `BUFFER_SIZE` bytes.
2. **Append:** Join the newly read data to the existing stash.
3. **Check:** Continue reading until a newline is found or EOF is reached.
4. **Extract:** Create a new string containing the next line, including `\n` if present.
5. **Preserve:** Keep the remaining unread content in the stash for the next call.
6. **Return:** Return the extracted line. Return `NULL` when there is no more data or an error occurs.

The stash is essential because `read()` can retrieve more data than what is needed for the current line.

### 2. Bonus implementation

The bonus implementation uses a **singly linked list** to maintain independent reading states for multiple file descriptors.

Instead of maintaining one stash for the entire function, each linked-list node stores its own file descriptor and stash.

Each node has the following structure:

```c
typedef struct s_list
{
    int             fd;
    char            *stash;
    struct s_list   *next;
}   t_list;
```

The linked list is managed through a single static pointer:

```c
static t_list *head_s;
```

Each node represents one file descriptor.

#### Node management

The `get_node()` function searches the linked list for an existing node matching the requested file descriptor.

- If a matching node exists, it is returned.
- Otherwise, a new node is allocated, initialized, and inserted at the beginning of the list.

This ensures that each file descriptor has its own independent stash.

#### Reading and buffering

The `readn()` function reads data into a temporary buffer and appends it to the stash belonging to the corresponding node.

Reading continues until a newline is found, EOF is reached, or an error occurs.

#### Line extraction

The `cleanreturn()` function:

- Searches for the next newline.
- Extracts the line from the beginning of the stash.
- Preserves the remaining unread content.
- Frees the previous stash after handling the allocations.

#### Memory cleanup

The `free_n()` function removes a node from the linked list.

It uses two pointers:

- `curr`: the node currently being examined.
- `prev`: the previous node, used to reconnect the list after removal.

The node's stash and the node itself are freed.

Nodes are removed when their stash is exhausted or when an error occurs.

#### Why a linked list?

A single stash cannot independently preserve the reading state of several file descriptors.

For example, calls can alternate between descriptors:

```c
get_next_line(fd1);
get_next_line(fd2);
get_next_line(fd1);
get_next_line(fd2);
```

The linked list ensures that each descriptor resumes reading from its own stash without mixing data.

## Instructions

### Requirements

- A C compiler (`cc`).
- The standard C library.
- A Unix-like environment.

### Compilation

The project must compile with:

```bash
-Wall -Wextra -Werror
```

The buffer size can be specified at compilation time using `-D BUFFER_SIZE=n`.

#### Mandatory

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

#### Bonus

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

`main.c` represents your own test program and is not part of the required submission files.

### Execution

Run the compiled program:

```bash
./gnl
```

You can experiment with different buffer sizes:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 ...
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 ...
cc -Wall -Wextra -Werror -D BUFFER_SIZE=9999 ...
```

### Memory checking

Valgrind can be used to detect invalid memory operations and investigate memory leaks:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./gnl
```

Make sure your tests consume the input completely when checking EOF-related cleanup.

## Project Structure

```text
get_next_line/
│
├── get_next_line.c
├── get_next_line_utils.c
├── get_next_line.h
│
├── get_next_line_bonus.c
├── get_next_line_utils_bonus.c
├── get_next_line_bonus.h
│
└── README.md
```

The mandatory and bonus implementations are kept in separate files, following the subject's requirements.

## Allowed Functions and Restrictions

The subject allows the following external functions:

- `read()`
- `malloc()`
- `free()`

Restrictions:

- `lseek()` is forbidden.
- Global variables are forbidden.
- Using Libft is forbidden.
- The project must follow the 42 Norm.

## Resources

### Documentation and references

- [42 Get Next Line Subject](https://cdn.intra.42.fr/pdf/pdf/XXXXX/en.subject.pdf)
- [Linux `read()` manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [Linux `open()` manual](https://man7.org/linux/man-pages/man2/open.2.html)
- [Linux `close()` manual](https://man7.org/linux/man-pages/man2/close.2.html)
- [GNU C Library documentation](https://www.gnu.org/software/libc/manual/)
- [Static variables in C](https://en.wikipedia.org/wiki/Static_variable)
- [Valgrind documentation](https://valgrind.org/docs/manual/manual.html)

### AI usage

AI tools were used as learning and assistance during the development of this project.

They helped with:

- Understanding static variables, file descriptors, `read()`.
- Reviewing memory allocation and deallocation logic.
- Investigating Valgrind reports and understanding memory ownership.
- Discussing edge cases and designing tests for different buffer sizes and multiple file descriptors.

The implementation and debugging process involved studying the concepts, testing the code, and evaluating the behavior of the functions.

AI was used as a supplementary learning resource, not as a replacement for understanding the implementation.
