/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/12 21:15:38 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/29 22:25:11 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_node	*find_min(t_stack *a)
{
	t_node	*curr;
	t_node	*min;

	curr = a->top;
	min = a->top;
	while (curr)
	{
		if (curr->rank < min->rank)
			min = curr;
		curr = curr->prev;
	}
	return (min);
}

void	simple_algo(t_stack *a, t_stack *b, t_flag *flag)
{
	t_node	*min;

	if (a->size <= 5)
		less_than_5(a, b, flag);
	else
	{
		while (a->size > 0)
		{
			if (is_sorted(a))
				break ;
			min = find_min(a);
			bring_to_top_a(min, a, flag);
			if (is_sorted(a))
				break ;
			pb(a, b, flag);
		}
		while (b->size > 0)
			pa(a, b, flag);
	}
}
