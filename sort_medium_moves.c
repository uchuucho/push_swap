/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium_moves.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/12 19:47:33 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 12:40:20 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_node	*target_finding_in_b(t_node *node, t_stack *b)
{
	t_node	*curr;
	t_node	*target;
	t_node	*max_node;

	if (!b->top)
		return (NULL);
	curr = b->top;
	target = NULL;
	max_node = b->top;
	while (curr)
	{
		if (curr->rank < node->rank)
		{
			if (!target || curr->rank > target->rank)
				target = curr;
		}
		if (curr->rank > max_node->rank)
			max_node = curr;
		curr = curr->prev;
	}
	if (!target)
		return (max_node);
	return (target);
}

t_node	*target_finding_in_a(t_node *node, t_stack *a)
{
	t_node	*curr;
	t_node	*target;
	t_node	*min_node;

	if (!a->top)
		return (NULL);
	target = NULL;
	curr = a->top;
	min_node = a->top;
	while (curr)
	{
		if (curr->rank > node->rank)
		{
			if (!target || curr->rank < target->rank)
				target = curr;
		}
		if (curr->rank < min_node->rank)
			min_node = curr;
		curr = curr->prev;
	}
	if (!target)
		return (min_node);
	return (target);
}

void	bring_to_top_a(t_node *node, t_stack *a, t_flag *flag)
{
	int	pos;

	pos = get_position(node, a);
	if (is_forward(pos, a->size))
	{
		while (a->top != node)
			ra(a, flag);
	}
	else
	{
		while (a->top != node)
			rra(a, flag);
	}
}

void	bring_to_top_b(t_node *target, t_stack *b, t_flag *flag)
{
	int	pos;

	pos = get_position(target, b);
	if (is_forward(pos, b->size))
	{
		while (b->top != target)
			rb(b, flag);
	}
	else
	{
		while (b->top != target)
			rrb(b, flag);
	}
}

void	rotate_both(t_node *node, t_stack *a, t_stack *b, t_flag *flag)
{
	int		pos_a;
	int		pos_b;
	t_node	*target;

	target = target_finding_in_b(node, b);
	pos_a = get_position(node, a);
	pos_b = get_position(target, b);
	if (is_forward(pos_a, a->size) && is_forward(pos_b, b->size))
	{
		while (a->top != node && b->top != target)
			rr(a, b, flag);
	}
	else if (!is_forward(pos_a, a->size) && !is_forward(pos_b, b->size))
	{
		while (a->top != node && b->top != target)
			rrr(a, b, flag);
	}
	bring_to_top_a(node, a, flag);
	bring_to_top_b(target, b, flag);
}
