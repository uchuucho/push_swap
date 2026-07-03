/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/20 08:45:42 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/29 22:07:13 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bits(int size)
{
	int	bits;
	int	max;

	max = size - 1;
	bits = 0;
	while (max > 0)
	{
		bits++;
		max >>= 1;
	}
	return (bits);
}

void	radix_algo(t_stack *a, t_stack *b, t_flag *flag)
{
	int	max_bits;
	int	bit;
	int	i;
	int	size;

	size = a->size;
	max_bits = get_max_bits(size);
	bit = 0;
	if (a->size <= 5)
		return (less_than_5(a, b, flag));
	while (bit < max_bits)
	{
		i = 0;
		while (i++ < size)
		{
			if (((a->top->rank >> bit) & 1) == 0)
				pb(a, b, flag);
			else
				ra(a, flag);
		}
		while (b->size > 0)
			pa(a, b, flag);
		bit++;
	}
	rotate_to_min(a, flag);
}
