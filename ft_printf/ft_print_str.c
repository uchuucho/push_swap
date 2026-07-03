/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_str.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/17 15:04:02 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 12:08:52 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_str(int fd, const char *s)
{
	int	len;

	if (!s)
	{
		if (write(fd, "(null)", 6) == -1)
			return (-1);
		return (6);
	}
	len = 0;
	while (s[len] != '\0')
		len++;
	if (write(fd, s, len) == -1)
		return (-1);
	return (len);
}
