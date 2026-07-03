/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 04:05:53 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/29 22:24:54 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_phase(t_stack *a, t_stack *b, t_flag *flag)
{
	t_node	*cheapest;

	while (a->size > 0)
	{
		cheapest = find_cheapest(a, b);
		rotate_both(cheapest, a, b, flag);
		pb(a, b, flag);
	}
}

void	pull_phase(t_stack *a, t_stack *b, t_flag *flag)
{
	while (b->size > 0)
		pa(a, b, flag);
}

void	rotate_to_min(t_stack *a, t_flag *flag)
{
	t_node	*min;
	int		pos;

	if (a->top->rank == 0)
		return ;
	min = a->top;
	pos = 0;
	while (min->rank != 0)
	{
		pos++;
		min = min->prev;
	}
	if (pos <= a->size / 2)
	{
		while (a->top->rank != 0)
			ra(a, flag);
	}
	else
	{
		while (a->top->rank != 0)
			rra(a, flag);
	}
}

void	turk_algo(t_stack *a, t_stack *b, t_flag *flag)
{
	if (a->size <= 5)
		less_than_5(a, b, flag);
	else
	{
		push_phase(a, b, flag);
		pull_phase(a, b, flag);
		rotate_to_min(a, flag);
	}
}
