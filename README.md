*This project has been created as part of the 42 curriculum by odaoud.*

# ft_printf

## Description

`ft_printf` is a reimplementation of the C standard library function `printf` for the 42 curriculum. The goal is to format and write text to standard output while learning variadic functions, argument types, parsing, base conversion, output control, and static library construction.

The project provides two implementations:

- The mandatory implementation supports character, string, pointer, signed integer, unsigned integer, hexadecimal, and percent conversions.
- The bonus implementation also supports flags, minimum field width, precision, and width or precision supplied with `*`.

Supported conversions are `%c`, `%s`, `%p`, `%d`, `%i`, `%u`, `%x`, `%X`, and `%%`. The bonus implementation handles `-`, `0`, `#`, `+`, space, width, and precision.

## Instructions

### Compilation

At the root of the repository, build the mandatory version:

```sh
make
```

Build the bonus implementation:

```sh
make bonus
```

Both targets create `libftprintf.a`. A clean rebuild can be performed with:

```sh
make re
make rebonus
```

Remove object files with `make clean`. Remove all generated objects and libraries with `make fclean`.

### Usage

Include the required header and compile an executable with the static library:

```sh
cc -Wall -Wextra -Werror -I. main.c libftprintf.a -o demo
```

For mandatory conversions:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello, %s! Number: %d\n", "42", 42);
    return (0);
}
```

For bonus formatting:

```c
#include "ft_printf_bonus.h"

int main(void)
{
    ft_printf("Padded: %+8d | Hex: %#08x\n", 42, 42);
    return (0);
}
```

The function returns the number of characters written, or `-1` when an invalid or missing format is encountered in the current implementation.

## Algorithm and Data Structures

### Mandatory algorithm

The mandatory entry point processes the format string from left to right. Ordinary characters are sent directly to `write` through Libft output helpers. At a `%` character, the next character is classified as a conversion and `va_arg` retrieves the corresponding variadic argument. Signed values are handled by `ft_putnbr_fd`; unsigned and hexadecimal values are converted recursively or iteratively by the base-conversion routine.

The mandatory implementation is small and linear in the number of characters in the format string: it does not store a copy of the formatted result. Its main data structure is the `va_list`, which provides sequential access to variadic arguments.

### Bonus algorithm

The bonus implementation uses a `t_data` structure as the central state holder. It contains the format string and current index, a `va_list`, the number of characters written, and a fixed-size output buffer. A `t_format` structure stores parsed flags, width, precision, conversion type, sign state, and a temporary digit buffer.

Parsing begins at a `%` and proceeds through the following stages:

1. Reset the format state.
2. Parse `-`, `0`, `#`, `+`, and space flags.
3. Parse numeric width or retrieve it with `*`.
4. Parse a precision after `.` or retrieve it with `*`.
5. Identify the conversion specifier and its base.
6. Retrieve the argument and dispatch it to the matching renderer.

Numeric values are converted into the `tmp_buf` character array using repeated division by base 10 or 16. The digits are stored in reverse while recursion unwinds, avoiding dynamically allocated intermediate strings. Rendering then calculates the sign, alternate prefix, zero padding, and space padding. For left alignment, the sign and value are rendered first and spaces follow; otherwise, leading spaces are rendered before the sign, zeros, and value.

### Data-structure justification

- `t_data` keeps all function state together and avoids passing many independent parameters between parser, renderer, and buffer functions.
- `t_format` separates formatting metadata from textual output, making it possible to parse once and calculate padding independently.
- `t_un_int_handler` is a union used to pass signed or unsigned integer values through the same conversion path.
- The temporary fixed-size buffer uses 64 bytes because the project only requires C integer and pointer representations supported by the target environment.
- The 4096-byte output buffer batches characters before calling `write`, reducing system-call count while preserving the original output order.

The bonus parser and renderer operate in linear time for the consumed format string and numeric digits. Recursive base conversion has depth proportional to the number of digits, while the fixed output buffer gives amortized linear output behavior.

## Project Structure

- `ft_printf.c`, `ft_putnbr_base.c`, and `ft_putptr.c` contain the mandatory implementation.
- `ft_printf_bonus.c`, `parsing_handler_bonus.c`, and `render_handler_bonus.c` initialize, parse, and dispatch bonus conversions.
- `buffer_handler_bonus.c` manages formatted output and buffered writes.
- `render_char_bonus.c`, `render_string_bonus.c`, and `render_int_numbers_bonus.c` perform conversion rendering and alignment.
- `ft_printf.h` and `ft_printf_bonus.h` declare the public API and internal structures.
- `libft/` contains the project Libft dependency.
- `printfTester/` contains an optional external test suite.

## Testing

Build the library before running tests:

```sh
make rebonus
cd printfTester
make
```

Additional local checks can be compiled manually with:

```sh
cc -Wall -Wextra -Werror -I. main.c libftprintf.a -o test_printf
./test_printf
```

## Resources

- `printf(3)` manual: <https://man7.org/linux/man-pages/man3/printf.3.html>
- `write(2)` manual: <https://man7.org/linux/man-pages/man2/write.2.html>
- <https://www.youtube.com/@onaecO>

AI usage:

AI was used to assist with the README, organize documentation, review the architecture, and identify edge cases in parsing and formatting. It was not used as a replacement for the implementation: conversion logic, parsing, rendering, data structures, and Makefile integration were examined and validated in the workspace. AI assistance was also used to suggest test scenarios and clarify `printf` behavior; final behavior was checked with local compilation and test output.
