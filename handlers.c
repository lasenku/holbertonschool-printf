#include <stdarg.h>
#include "main.h"

/**
 * print_char - prints a character argument
 * @ap: pointer to the list of arguments
 *
 * Return: number of characters printed
 */
int print_char(va_list *ap)
{
	return (_putchar((char)va_arg(*ap, int)));
}

/**
 * print_string - prints a string argument
 * @ap: pointer to the list of arguments
 *
 * Return: number of characters printed
 */
int print_string(va_list *ap)
{
	char *s = va_arg(*ap, char *);
	int i = 0;

	if (s == NULL)
		s = "(null)";

	while (s[i] != '\0')
	{
		_putchar(s[i]);
		i++;
	}

	return (i);
}

/**
 * print_percent - prints a percent sign
 * @ap: pointer to the list of arguments (unused)
 *
 * Return: number of characters printed
 */
int print_percent(va_list *ap)
{
	(void)ap;
	return (_putchar('%'));
}
