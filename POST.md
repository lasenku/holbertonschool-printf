AI as a Code Reviewer: Auditing a Custom printf in C
Dec 17, 2026 · @khawla
Introduction
I asked an AI to review my C code. The code is _printf, a small reimplementation of the C library's printf that I developed in a systems programming project.
The implementation supports %c, %s, %%, %d and %i. It has four source files: _printf.c (the main loop and a dispatcher), handlers.c (one function per specifier), _putchar.c (one write call per character) and main.h (prototypes). It compiles with gcc -Wall -Werror -Wextra -pedantic -std=gnu89.
The goal was not to improve the code. I wanted to judge how well an AI reasons about low-level C: variadic arguments, undefined behavior and system calls. Claude reviewed the whole codebase.
Focus Area: Variadic Argument Handling (va_list)
Variadic argument handling was chosen as the deep-dive area. It is the core risk of any printf: the function does not know how many arguments it received or what their types are. The format string is the only source of that information.
If the format says %d and the caller passes a string, va_arg reads the wrong bytes and the behavior is undefined. If the format asks for more arguments than were passed, the program reads garbage from the stack. The compiler cannot catch this inside _printf itself. Correct use of va_start, va_arg, va_copy and va_end is therefore where a review of this code matters most.
AI Prompt
This is the exact prompt I sent, together with all four source files. It asks for a review only, with no rewriting, optimizing or fixing. The tool used was Claude.
You are a senior C systems programmer acting as a code reviewer.
Review the following complete printf implementation. Do NOT rewrite,
optimize, or fix the code. Only give feedback on:
1. Code structure and readability
2. Logical correctness
3. Memory safety and low-level concerns
4. Edge cases and undefined behavior
5. Efficiency and architectural decisions
Pay special attention to how va_list/va_arg are used.
Be specific: cite function names and explain why each issue matters.
Summary of AI Feedback
The review made five main points. 
Structure: the code is small, readable and split sensibly into dispatcher, handlers and output function.
Variadic handling: va_list is passed by pointer, va_end is called on every exit path, and va_arg(*ap, int) is used correctly for %c.
Edge cases: NULL strings, NULL format and a trailing % are handled. Unknown specifiers are printed literally.
Integer printing: INT_MIN is converted without overflow.
Efficiency: one write system call per character is slow, and write errors are not propagated correctly.

Critical Evaluation
Most of the variadic-handling feedback was correct, and the real weaknesses were elsewhere.
Variadic argument handling (focus area)
Correct: va_list passed by pointer. handle_spec and every handler take va_list *ap. Passing a va_list by value to a helper leaves the caller's list in an indeterminate state after the helper calls va_arg, so the pointer design is the safe one.
Correct: va_end on every path. It is called before the early return (-1) and after the loop.
Correct: (char)va_arg(*ap, int). A char argument is promoted to int when passed through ..., so reading it as char would itself be undefined behavior.
Not a bug: no va_copy. The arguments are read once, in order. va_copy would only matter if the list had to be traversed twice.
Real limit, not a fixable bug: a mismatch between the format and the real arguments, such as %d with no argument, is undefined behavior. C gives no way to detect it at runtime. The -Wno-format flag also hides the compiler warnings that would help.

Rest of the codebase
Correct and useful: one write per character. A 100-character string costs 100 system calls. 
Correct and useful: error handling. _putchar returns -1 when write fails, and _printf adds that value to the count. print_string ignores the return value completely. The returned count can be wrong.
Correct but minor: unsupported specifiers. %5d prints %5 and then d. That differs from the real printf, though it is acceptable for this project's scope.

Reflection on AI as a Reviewer
Strengths. The AI was fast and read the whole codebase consistently. It knew the standard rules of stdarg.h and caught the system-call cost and the error-propagation gap.
Limitations. The AI reasons about code as text, not as a running program. It cannot run valgrind or strace, so claims about performance, memory and undefined behavior stay unverified until a human tests them. It also tends to pad its review with generic style advice that has no technical content.
Risks in low-level C. A confident wrong answer is the main danger. "Add va_copy" or "pass va_list by value" sounds plausible, yet the first adds nothing here and the second introduces undefined behavior. Someone who accepts such advice without checking the ISO C rules would make the code worse.
Conclusion
AI is useful as a first-pass reviewer of systems code, and it should not be the final one. It is good at spotting patterns such as the per-character write cost and incomplete error handling, and it saves time on a first read.
It should not be trusted on undefined behavior, ownership or variadic rules without verification. Every technical claim needs a check against the C standard, the man pages, or a real tool such as strace or valgrind.
The rule after this project: use AI to generate questions to investigate, and use the standard and the tools to decide the answers.
