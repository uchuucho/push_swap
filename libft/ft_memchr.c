/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 09:22:12 by alehiany          #+#    #+#             */
/*   Updated: 2026/05/14 11:22:44 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	const unsigned char	*res_str;
	size_t				i;

	res_str = (const unsigned char *)s;
	i = 0;
	while (i < n)
	{
		if (res_str[i] == (unsigned char)c)
			return ((void *)(res_str + i));
		i++;
	}
	return (NULL);
}
