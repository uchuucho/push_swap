/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/12 19:05:50 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/29 22:14:48 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort2(t_stack *a, t_flag *flag)
{
	if (!a->top || !a->top->prev)
		return ;
	if (a->top->rank > a->bottom->rank)
		sa(a, flag);
}

void	sort3(t_stack *a, t_flag *flag)
{
	int	top;
	int	mid;
	int	bot;

	if (!a->top || !a->top->prev || !a->top->prev->prev)
		return ;
	top = a->top->rank;
	mid = a->top->prev->rank;
	bot = a->bottom->rank;
	if (top > mid && mid < bot && top < bot)
		sa(a, flag);
	else if (top > mid && mid > bot)
	{
		sa(a, flag);
		rra(a, flag);
	}
	else if (top > mid && mid < bot && top > bot)
		ra(a, flag);
	else if (top < mid && mid > bot && top < bot)
	{
		sa(a, flag);
		ra(a, flag);
	}
	else if (top < mid && mid > bot && top > bot)
		rra(a, flag);
}

void	sort4(t_stack *a, t_stack *b, t_flag *flag)
{
	t_node	*curr;

	curr = a->top;
	while (curr && curr->rank != 0)
		curr = curr->prev;
	bring_to_top_a(curr, a, flag);
	if (is_sorted(a))
		return ;
	pb(a, b, flag);
	sort3(a, flag);
	pa(a, b, flag);
}

void	sort5(t_stack *a, t_stack *b, t_flag *flag)
{
	t_node	*curr;

	curr = a->top;
	while (curr && curr->rank != 0)
		curr = curr->prev;
	bring_to_top_a(curr, a, flag);
	if (is_sorted(a))
		return ;
	pb(a, b, flag);
	curr = a->top;
	while (curr && curr->rank != 1)
		curr = curr->prev;
	bring_to_top_a(curr, a, flag);
	if (is_sorted(a))
		return ;
	pb(a, b, flag);
	sort3(a, flag);
	pa(a, b, flag);
	pa(a, b, flag);
}

void	less_than_5(t_stack *a, t_stack *b, t_flag *flag)
{
	if (a->size == 2)
		sort2(a, flag);
	else if (a->size == 3)
		sort3(a, flag);
	else if (a->size == 4)
		sort4(a, b, flag);
	else if (a->size == 5)
		sort5(a, b, flag);
}
