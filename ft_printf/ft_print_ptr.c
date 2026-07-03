/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ptr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/17 15:04:18 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 12:09:48 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_ptr(int fd, void *ptr)
{
	unsigned long	addr;
	int				ret;

	if (!ptr)
		return (ft_print_str(fd, "(nil)"));
	addr = (unsigned long)ptr;
	if (write(fd, "0x", 2) == -1)
		return (-1);
	ret = ft_print_hex(fd, addr, 0);
	if (ret == -1)
		return (-1);
	return (ret + 2);
}
