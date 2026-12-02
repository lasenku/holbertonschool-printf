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

/**
 * print_int - prints an int argument in decimal
 * @ap: pointer to the list of arguments
 *
 * Return: number of characters printed
 */
int print_int(va_list *ap)
{
	int num = va_arg(*ap, int);
	unsigned int n;
	char buf[12];
	int i = 0, count = 0;

	if (num < 0)
	{
		count += _putchar('-');
		n = (unsigned int)(-(num + 1)) + 1;
	}
	else
		n = (unsigned int)num;

	do {
		buf[i++] = (n % 10) + '0';
		n /= 10;
	} while (n > 0);

	while (i > 0)
		count += _putchar(buf[--i]);

	return (count);
}
