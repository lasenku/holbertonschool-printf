# _printf

A custom implementation of the C `printf` function.

## Prototype

    int _printf(const char *format, ...);

Returns the number of characters printed (excluding the null byte), or -1 on error.

## Supported conversion specifiers

| Specifier | Description |
|-----------|-------------|
| `%c` | prints a character |
| `%s` | prints a string (`(null)` if the pointer is NULL) |
| `%%` | prints a percent sign |
| `%d`, `%i` | prints a signed decimal integer |

## Files

| File | Description |
|------|-------------|
| `main.h` | Header file with prototypes |
| `_printf.c` | The `_printf` function |
| `handlers.c` | Functions that print each specifier |
| `_putchar.c` | Writes one character to stdout |

## Compilation

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c -o printf
