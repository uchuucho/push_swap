/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 07:42:19 by alehiany          #+#    #+#             */
/*   Updated: 2026/05/14 12:28:41 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	char	*res;
	int		i;

	i = 0;
	res = (char *)s;
	while (s[i] != '\0')
	{
		if (s[i] == (char)c)
			return (&res[i]);
		i++;
	}
	if ((char)c == '\0')
		return (&res[i]);
	return (NULL);
}
