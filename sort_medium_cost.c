/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium_cost.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/12 20:24:08 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 12:22:51 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_position(t_node *node, t_stack *s)
{
	int		pos;
	t_node	*curr;

	curr = s->top;
	pos = 0;
	while (curr)
	{
		if (curr == node)
			return (pos);
		pos++;
		curr = curr->prev;
	}
	return (-1);
}

int	rotation_cost(int pos, int size)
{
	if (pos <= size / 2)
		return (pos);
	return (size - pos);
}

int	is_forward(int pos, int size)
{
	if (pos <= size / 2)
		return (1);
	return (0);
}

int	cost_calculation(t_node *node, t_stack *a, t_stack *b)
{
	int		pos_a;
	int		pos_b;
	t_node	*target;

	target = target_finding_in_b(node, b);
	if (!target)
		return (1 + rotation_cost(get_position(node, a), a->size));
	pos_a = get_position(node, a);
	pos_b = get_position(target, b);
	if (is_forward(pos_a, a->size) == is_forward(pos_b, b->size))
	{
		if (rotation_cost(pos_a, a->size) > rotation_cost(pos_b, b->size))
			return (1 + rotation_cost(pos_a, a->size));
		return (1 + rotation_cost(pos_b, b->size));
	}
	return (1 + rotation_cost(pos_a, a->size) + rotation_cost(pos_b, b->size));
}

t_node	*find_cheapest(t_stack *a, t_stack *b)
{
	t_node	*curr;
	t_node	*cheapest;
	int		min_cost;
	int		cost;

	if (!a->top)
		return (NULL);
	curr = a->top;
	cheapest = curr;
	min_cost = cost_calculation(curr, a, b);
	while (curr)
	{
		cost = cost_calculation(curr, a, b);
		if (cost < min_cost)
		{
			min_cost = cost;
			cheapest = curr;
		}
		curr = curr->prev;
	}
	return (cheapest);
}
