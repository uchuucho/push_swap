/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_uint.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/17 15:04:26 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 12:09:07 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_uint(int fd, unsigned int n)
{
	int	count;
	int	ret;

	count = 0;
	if (n >= 10)
	{
		ret = ft_print_uint(fd, n / 10);
		if (ret == -1)
			return (-1);
		count += ret;
	}
	if (write(fd, &"0123456789"[n % 10], 1) == -1)
		return (-1);
	return (count + 1);
}
