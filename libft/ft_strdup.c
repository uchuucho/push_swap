/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 07:42:35 by alehiany          #+#    #+#             */
/*   Updated: 2026/05/07 15:34:37 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s)
{
	char	*res;
	int		len_s;
	int		i;

	len_s = 0;
	i = 0;
	while (s[len_s] != '\0')
		len_s++;
	res = (char *)malloc((len_s + 1) * sizeof(char));
	if (!res)
		return (NULL);
	while (i < len_s)
	{
		res[i] = s[i];
		i++;
	}
	res[i] = '\0';
	return (res);
}
