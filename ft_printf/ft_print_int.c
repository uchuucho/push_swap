/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_int.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/17 15:03:54 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 12:08:15 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_print_long(int fd, long ln)
{
	int		count;
	int		ret;

	count = 0;
	if (ln < 0)
	{
		if (write(fd, "-", 1) == -1)
			return (-1);
		count++;
		ln *= -1;
	}
	if (ln >= 10)
	{
		ret = ft_print_long(fd, ln / 10);
		if (ret == -1)
			return (-1);
		count += ret;
	}
	if (write(fd, &"0123456789"[ln % 10], 1) == -1)
		return (-1);
	return (count + 1);
}

int	ft_print_int(int fd, int n)
{
	return (ft_print_long(fd, (long)n));
}
