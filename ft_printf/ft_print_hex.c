/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/17 15:04:08 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 12:07:30 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static const char	*get_base(int upper)
{
	if (upper)
		return ("0123456789ABCDEF");
	return ("0123456789abcdef");
}

int	ft_print_hex(int fd, unsigned long n, int upper)
{
	const char	*base;
	int			count;
	int			ret;

	base = get_base(upper);
	count = 0;
	if (n >= 16)
	{
		ret = ft_print_hex(fd, n / 16, upper);
		if (ret == -1)
			return (-1);
		count += ret;
	}
	if (write(fd, &base[n % 16], 1) == -1)
		return (-1);
	return (count + 1);
}
