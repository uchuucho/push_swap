/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ranks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 11:36:28 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 12:21:20 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	copy_to_array(int *arr, t_stack *a)
{
	int		i;
	t_node	*curr;

	i = 0;
	curr = a->bottom;
	while (i < a->size)
	{
		arr[i] = curr->val;
		curr = curr->next;
		i++;
	}
}

void	sort_array(int *arr, int size)
{
	int	i;
	int	j;
	int	key;

	i = 1;
	while (i < size)
	{
		key = arr[i];
		j = i - 1;
		while (j >= 0 && arr[j] > key)
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = key;
		i++;
	}
}

void	find_rank(int *arr, t_stack *a)
{
	int		i;
	t_node	*curr;

	i = 0;
	while (i < a->size)
	{
		curr = a->bottom;
		while (curr)
		{
			if (curr->val == arr[i])
				curr->rank = i;
			curr = curr->next;
		}
		i++;
	}
}

void	assign_ranks(t_stack *a)
{
	int	*arr;

	arr = malloc(a->size * sizeof(int));
	if (!arr)
		return ;
	copy_to_array(arr, a);
	sort_array(arr, a->size);
	find_rank(arr, a);
	free(arr);
}
