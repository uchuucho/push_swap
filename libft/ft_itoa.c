/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 16:40:27 by alehiany          #+#    #+#             */
/*   Updated: 2026/05/11 15:01:19 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_digits(int n)
{
	int		digit_count;
	long	ln;

	ln = n;
	digit_count = 0;
	if (ln == 0)
		return (1);
	if (ln < 0)
	{
		ln *= -1;
		digit_count++;
	}
	while (ln != 0)
	{
		ln /= 10;
		digit_count++;
	}
	return (digit_count);
}

char	*ft_itoa(int n)
{
	int		digit_count;
	long	ln;
	char	*res;

	digit_count = count_digits(n);
	ln = n;
	res = ft_calloc((digit_count + 1), sizeof(char));
	if (!res)
		return (NULL);
	if (n < 0)
	{
		res[0] = '-';
		ln *= (-1);
	}
	if (ln == 0)
		res[0] = '0';
	while (ln > 0)
	{
		res[digit_count - 1] = (ln % 10) + '0';
		ln /= 10;
		digit_count--;
	}
	return (res);
}
