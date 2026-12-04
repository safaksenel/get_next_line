# get_next_line — Score: 125/100

Line-by-line file descriptor reader in C supporting arbitrary `BUFFER_SIZE` values and zero memory leaks.

## Files
- **Mandatory:** `get_next_line.h`, `get_next_line.c`, `get_next_line_utils.c`
- **Bonus (Multi-FD):** `get_next_line_bonus.h`, `get_next_line_bonus.c`, `get_next_line_utils_bonus.c` — reads seamlessly across multiple file descriptors simultaneously using a single `static` pointer table (`FD_MAX 1024`).

## Usage
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```
