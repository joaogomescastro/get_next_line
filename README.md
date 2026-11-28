*This project has been created as part of the 42 curriculum by joaocast.*

# get_next_line

## Description

`get_next_line` is a C function that reads from a file descriptor and returns **one line per call**.

```c
char	*get_next_line(int fd);
```

The goal of the project is to practise file reading, dynamic memory management and static variables.

| Situation | Return value |
|---|---|
| A line was read | The line, including the terminating `\n` if there is one |
| End of file, with nothing left to return | `NULL` |
| Invalid arguments, `read` error or `malloc` failure | `NULL` |

The returned line is allocated with `malloc`, so the caller must `free` it.

### Files

| Part | Files |
|---|---|
| Mandatory | `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h` |
| Bonus | `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h` |

The bonus version uses a single static variable and can read from several file descriptors, alternating between them, without mixing their contents.

## Instructions

`get_next_line` is a function, not a standalone program. To run it, you need your own `main`.

### Example `main.c`

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(int argc, char **argv)
{
	int		fd;
	char	*line;

	if (argc != 2)
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

### Compilation and execution

Mandatory part:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
./gnl file.txt
```

Bonus part (first change the include in `main.c` to `get_next_line_bonus.h`):

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
./gnl_bonus file.txt
```

`BUFFER_SIZE` is the maximum number of bytes requested in each call to `read`. It can be changed at compile time and defaults to 42.

The example above reads a single file. To test the bonus with several files, open each one and alternate the calls:

```c
line = get_next_line(fd_a);
/* use and free line */
line = get_next_line(fd_b);
/* use and free line */
line = get_next_line(fd_a);
```

### Memory check

If Valgrind is installed, compile with `-g` and run:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./gnl file.txt
```

## Algorithm

### The problem

`read` works with blocks of bytes, not lines. One block may contain only part of a line, or the end of one line and the beginning of the next. Any bytes read but not yet returned must be kept for the next call.

### The solution

The function keeps those bytes in a static string, called `temp`. Each call has three steps.

1. **Read (`read_to_temp`)**: if `temp` already contains a `\n`, nothing is read. Otherwise, blocks of up to `BUFFER_SIZE` bytes are read and appended to `temp` until the new block contains a `\n`, `read` returns 0, or an error occurs. Only the new block is searched for `\n`, because the previous content is already known not to have one.
2. **Extract (`extract_line`)**: a new string is created with the content of `temp` up to and including the first `\n`, or up to the end if there is no `\n`.
3. **Save (`save_rest`)**: whatever comes after that line replaces `temp`, and the old string is freed.

Example with `BUFFER_SIZE=5` and the content `ola\nmundo\n\nfim`:

| Call | Returns | Kept in `temp` |
|---|---|---|
| 1 | `ola\n` | `m` |
| 2 | `mundo\n` | empty string |
| 3 | `\n` | `fim` |
| 4 | `fim` | `NULL` |
| 5 | `NULL` | `NULL` |

### Error handling

If an allocation or `read` fails, the function returns `NULL` and frees the stored text for that file descriptor. This includes a failure while saving the remaining text: the line already extracted is also freed, so that a partial result is not returned as a success.

### Multiple file descriptors (bonus)

The bonus replaces the single pointer with an array indexed by the file descriptor:

```c
static char	*temp[OPEN_MAX];
```

Each descriptor has its own stored text, while the code still uses only one static variable. Descriptors that are negative or not lower than `OPEN_MAX` are rejected. `OPEN_MAX` is set to 1024 in the header if the included system headers do not define it.

### Justification

- **Reads only as needed:** reading stops once a line is available, so the whole file does not have to be loaded first. A block may still include text from the following lines.
- **Keeps the leftover:** a static variable preserves its value between calls without using a global variable.
- **Simple structure:** reading, extracting and saving are separate functions, which makes each one easier to understand and test.
- **Direct access in the bonus:** using the descriptor as an index finds its stored text immediately, with no search. The trade-off is an array of `OPEN_MAX` pointers, even when few descriptors are in use.

### Limitations

- Each block appended to `temp` creates a new string and copies the existing text. For very long lines with a small `BUFFER_SIZE`, this repeated copying becomes slow (quadratic time).
- `NULL` is returned both at end of file and on error, so the caller cannot tell them apart from the return value alone.
- The function works with C strings, so it is not suitable for files containing `\0` bytes.

## Resources

### References

- [`read(2)` manual page](https://man7.org/linux/man-pages/man2/read.2.html)
- [`open(2)` manual page](https://man7.org/linux/man-pages/man2/open.2.html)
- [`malloc(3)` and `free` manual page](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Storage duration in C, including `static`](https://en.cppreference.com/w/c/language/storage_duration)
- [Valgrind Quick Start Guide](https://valgrind.org/docs/manual/quick-start.html)
- [Norminette](https://github.com/42School/norminette)

### Use of AI

An AI assistant (Claude, by Anthropic) was used in this project for the following tasks:

- **Debugging:** finding the cause of a segmentation fault in `ft_strjoin` (`s1` being `NULL`), and mistakes made while creating the bonus version (such as the declaration of the static array).
- **Code suggestions (mandatory and bonus):** checking the result of `ft_strjoin` and shortening an error path in `read_to_temp`; handling failures of line extraction and of saving the leftover in `get_next_line`; changing `read_to_temp` so that it searches only the new block for `\n`.
- **Bonus:** proposing the array indexed by file descriptor and the corresponding range check.
- **Learning:** explaining file descriptors, static variables, compilation commands, the reading algorithm and the reasons for the fixes.
- **Testing:** providing test `main` functions and commands, testing copies of the code (including with Valgrind and simulated `malloc` failures), and helping to interpret tester output.
- **Documentation:** writing this README.