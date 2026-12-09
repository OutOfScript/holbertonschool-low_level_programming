# C - File I/O

Reading, creating, appending to and copying files with the `open`, `read`, `write` and `close` system calls.

| File | Description |
| --- | --- |
| `main.h` | Prototypes of all functions and `_putchar` |
| `0-read_textfile.c` | Reads a text file and prints up to `letters` characters to standard output |
| `1-create_file.c` | Creates a file (`rw-------`), truncates it if it exists, and writes text to it |
| `2-append_text_to_file.c` | Appends text at the end of an existing file |
| `3-cp.c` | Program that copies the content of a file to another file (`cp file_from file_to`) |

## Exit codes of `3-cp`

| Code | Reason |
| --- | --- |
| `97` | Wrong number of arguments |
| `98` | Can't read from `file_from` |
| `99` | Can't create or write to `file_to` |
| `100` | Can't close a file descriptor |
