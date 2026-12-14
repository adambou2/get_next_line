*This project has been created as part of the 42 curriculum by abouhou.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor. Each call to `get_next_line(fd)` returns the next line of the file (including the trailing `\n`, if there is one), and `NULL` when there is nothing left to read or when an error occurs.

The goal of the project is to learn about:

- file descriptors and the `read()` system call,
- `static` variables, which keep their value between function calls,
- dynamic memory management (`malloc` / `free`) and avoiding leaks,
- handling arbitrary `BUFFER_SIZE` values and arbitrary line lengths.

The function works on regular files, standard input, and pipes.

### Files

| File | Content |
|---|---|
| `get_next_line.c` | Main function and its static helpers |
| `get_next_line_utils.c` | String helpers (`ft_strlen`, `ft_strchr`, `ft_strdup`, `ft_strjoin`, `ft_substr`) |
| `get_next_line.h` | Prototypes, `BUFFER_SIZE` default, includes |
| `get_next_line_bonus.c` | Bonus: same logic, one static array handling multiple fds |
| `get_next_line_utils_bonus.c` | Bonus: helpers |
| `get_next_line_bonus.h` | Bonus: header |

## Instructions

### Compilation

The function must compile with or without `-D BUFFER_SIZE`. If it is not given, the header defines a default value of 42.

```bash
# Mandatory part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c

# Bonus part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

`main.c` is your own test program, which is not part of the submission.

### Usage

```c
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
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

The caller owns each returned line and must `free` it.

### Testing

```bash
# Different buffer sizes
cc -Wall -Wextra -Werror -g -D BUFFER_SIZE=1        *.c && ./a.out
cc -Wall -Wextra -Werror -g -D BUFFER_SIZE=9999     *.c && ./a.out
cc -Wall -Wextra -Werror -g -D BUFFER_SIZE=10000000 *.c && ./a.out

# Standard input
printf 'hello\nadam\n' | ./a.out

# Leaks
valgrind --leak-check=full ./a.out
```

Cases worth testing: empty file, file containing only `\n`, last line without `\n`, several consecutive newlines, very long lines, invalid fd (`-1`), standard input, and (bonus) alternating reads between several fds.

## Algorithm

### Idea

`read()` has no notion of lines. It returns up to `BUFFER_SIZE` raw bytes, so a chunk can contain half a line, exactly one line, or several lines. The function therefore keeps a **stash**: a `static` string that stores the bytes that have been read but not yet returned.

Each call does three steps:

1. **Fill**: while the stash contains no `\n` and `read()` has not reached the end of the file, read a chunk and append it to the stash.
2. **Extract**: copy everything up to and including the first `\n` (or the whole stash at EOF) into a new string. This is the line that is returned.
3. **Trim**: replace the stash with whatever follows the `\n`, so the next call starts from there.

### Functions

| Function | Role |
|---|---|
| `read_to_stash` | Loops on `read()` until the stash has a `\n` or EOF is reached; allocates the read buffer on the heap |
| `append_chunk` | Joins stash and new chunk, frees the old stash |
| `extract_line` | Returns the first line of the stash, or `NULL` if the stash is empty |
| `trim_stash` | Returns the text after the first `\n`, frees the old stash |

### Why this design

- **Static stash**: it is the only way to keep leftover bytes between calls without a global variable (forbidden by the subject).
- **Reading only as much as needed**: the loop stops as soon as a `\n` is in the stash, so the file is never read entirely in advance, as the subject asks.
- **Heap-allocated read buffer**: with a huge `BUFFER_SIZE` (for example 10000000), a stack array could overflow the stack, while `malloc` handles it safely.
- **`buf[bytes] = '\0'` after every read**: `read()` does not null-terminate, and the string helpers rely on the terminator.
- **Correct for any `BUFFER_SIZE >= 1`**: the result depends only on the file content, never on the buffer size. Only the number of system calls changes (a small buffer means more calls). `BUFFER_SIZE <= 0` returns `NULL`.
- **Stash checked before reading**: if the stash already contains a full line from an earlier chunk, no `read()` happens at all.
- **Memory**: every function that replaces the stash frees the old one, and the stash is freed and reset to `NULL` at EOF or on error, so there are no leaks.

### Complexity

Each chunk is appended with `ft_strjoin`, which copies the stash. For a very long line read with a small buffer, this makes the work for that single line roughly quadratic in its length. This is an accepted trade-off for simplicity.

### Bonus

The bonus keeps the same algorithm but replaces the single static pointer with one static array of pointers indexed by file descriptor:

```c
static char	*stash[MAX_FD];
```

Each fd has its own independent leftover text, so reads on fd 3, 4 and 5 can be interleaved without mixing lines. It uses exactly one static variable, as required, and the fd is bounds-checked (`fd >= MAX_FD` returns `NULL`) to avoid out-of-range access.

## Resources

### References

- `man 2 read`, `man 3 malloc`, `man 3 free`
- Explanations of `static` variables and storage duration in C
- Documentation on file descriptors on Unix systems
- 42 Norm documentation

### Use of AI

AI chat bot was used as a learning and review tool for this project, for the following tasks:

- Explaining concepts: file descriptors, the behavior of `read()`, `BUFFER_SIZE` trade-offs, `static` variables, and pointer versus character expressions such as `stash + i + 1` and `stash[i + 1]`.
- Reviewing my first implementation and pointing out bugs (reading into a `NULL` buffer, a single `read()` instead of a loop, misplaced static variable, memory leaks).
- Suggesting a restructured design (`get_line`, `get_next`, `rest`) that fits the Norm limit of 5 functions per file, and adapting it to the bonus.
- Helping write test commands and this README.
