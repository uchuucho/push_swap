/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/17 15:03:05 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 12:06:51 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	find_specifier(int fd, char format, va_list *args)
{
	if (format == 'c')
		return (ft_print_char(fd, (char)va_arg(*args, int)));
	if (format == 's')
		return (ft_print_str(fd, va_arg(*args, char *)));
	if (format == 'p')
		return (ft_print_ptr(fd, va_arg(*args, void *)));
	if (format == 'd' || format == 'i')
		return (ft_print_int(fd, va_arg(*args, int)));
	if (format == 'u')
		return (ft_print_uint(fd, va_arg(*args, unsigned int)));
	if (format == 'x')
		return (ft_print_hex(fd, va_arg(*args, unsigned int), 0));
	if (format == 'X')
		return (ft_print_hex(fd, va_arg(*args, unsigned int), 1));
	if (format == '%')
		return (ft_print_char(fd, '%'));
	if (format == '\0')
		return (-1);
	if (write(fd, "%", 1) == -1 || write(fd, &format, 1) == -1)
		return (-1);
	return (2);
}

int	ft_printf(int fd, const char *format, ...)
{
	int		chars_printed;
	int		ret;
	va_list	args;

	if (!format)
		return (-1);
	va_start(args, format);
	chars_printed = 0;
	while (*format)
	{
		if (*format == '%' && *(format + 1))
		{
			format++;
			ret = find_specifier(fd, *format, &args);
			if (ret == -1)
				return (va_end(args), -1);
			chars_printed += ret;
			format++;
		}
		else if (write(fd, format++, 1) == -1)
			return (va_end(args), -1);
		else
			chars_printed++;
	}
	return (va_end(args), chars_printed);
}
