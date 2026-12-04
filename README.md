*This activity has been created as part of the 42 curriculum by rphilipo.*

# get_next_line

## Description

**get_next_line** is a foundational C programming project at 42. The goal of this project is to write a function that reads and returns a single line ending with a newline character (`\n`) from a file descriptor, one line at a time, across successive calls.

Through this activity, several core programming concepts are explored:
* **Static variables** in C and how their lifetime persists across function calls.
* **File descriptors (FDs)** and low-level file manipulation using `read()`.
* **Dynamic memory allocation** (`malloc` and `free`) and strict prevention of memory leaks.
* **Buffer management** with a configurable `BUFFER_SIZE` defined at compilation time.

## Instructions

### Compilation

Since `get_next_line` is a function rather than a standalone program, you must compile it alongside your own `main.c` file. You can define the buffer size at compile time using the `-D BUFFER_SIZE=n` flag (if omitted, a default value defined in `get_next_line.h` will be used).

To compile the mandatory part:
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

To compile the bonus part (supporting multiple file descriptors simultaneously):
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

### Testing & Execution

You can use the following `main.c` to test reading from either a file passed as an argument or from standard input (`stdin`):

```c
#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

int	main(int ac, char **av)
{
	int		fd;
	int		n;
	char	*line;

	fd = 0;
	if (ac == 2)
		fd = open(av[1], O_RDONLY);
	n = 1;
	line = get_next_line(fd);
	while (line)
	{
		printf("%d: [%s]\n", n++, line);
		free(line);
		line = get_next_line(fd);
	}
	if (fd > 0)
		close(fd);
	return (0);
}
```
*(Note: `<fcntl.h>` was added to the test snippet to ensure `open` and `O_RDONLY` compile cleanly without implicit declaration warnings).*

**Run with a file:**
```bash
./gnl path/to/your/test_file.txt
```

**Run with piped input:**
```bash
printf "test\nbonjour a tous\n42\n" | ./gnl
```

**Run interactively with standard input (`stdin`):**
```bash
./gnl
```
*(Type your text, press Enter to test line reading, and press `Ctrl+D` to send EOF).*

## Resources

### Classic References
* **Linux Manual Pages:** `man 2 read`, `man 2 open`, `man 2 close`, `man 3 malloc`, `man 3 free`.
* **Static Variables in C:** [GeeksforGeeks - Static Variables in C](https://geeksforgeeks.org) for understanding memory persistence in the data/BSS segment.
* **File Descriptors:** [Wikipedia - File descriptor](https://wikipedia.org) and standard POSIX I/O documentation.
* **42 Docs / Guides:** Community-driven documentation on edge cases (empty files, missing trailing `\n`, huge or tiny `BUFFER_SIZE` values like `1` or `10000000`).

### AI Usage
AI tools were used during this project strictly as a learning and productivity aid, in compliance with 42's pedagogical guidelines:
* **Conceptual Understanding:** Clarifying how static variables behave in memory across multiple function calls and understanding file offset management by the kernel.
* **Edge-Case Brainstorming:** Generating test scenarios (e.g., `BUFFER_SIZE=1`, files without trailing newlines, binary files, invalid file descriptors) to ensure robustness.
* **Documentation:** Structuring and formatting this `README.md` file.
* *Note: All core algorithm design, C implementation, and debugging were written and verified manually without AI code generation.*

