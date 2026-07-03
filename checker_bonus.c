/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 10:10:34 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 17:29:52 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_op(char *op, char *name)
{
	int	len;

	len = ft_strlen(name);
	if (ft_strncmp(op, name, len))
		return (0);
	if (op[len] == '\n')
	{
		if (op[len + 1] == '\0')
			return (1);
		return (0);
	}
	if (op[len] == '\0')
		return (1);
	return (0);
}

int	execute_op2(t_stack *a, t_stack *b, char *op)
{
	if (is_op(op, "rra"))
		reverse_rotate(a);
	else if (is_op(op, "rrb"))
		reverse_rotate(b);
	else if (is_op(op, "rrr"))
	{
		reverse_rotate(a);
		reverse_rotate(b);
	}
	else
		return (0);
	return (1);
}

int	execute_op(t_stack *a, t_stack *b, char *op)
{
	if (is_op(op, "sa"))
		swap(a);
	else if (is_op(op, "sb"))
		swap(b);
	else if (is_op(op, "ss"))
	{
		swap(a);
		swap(b);
	}
	else if (is_op(op, "ra"))
		rotate(a);
	else if (is_op(op, "rb"))
		rotate(b);
	else if (is_op(op, "rr"))
	{
		rotate(a);
		rotate(b);
	}
	else if (is_op(op, "pa"))
		transfer_top(b, a);
	else if (is_op(op, "pb"))
		transfer_top(a, b);
	else
		return (execute_op2(a, b, op));
	return (1);
}

void	process_input(t_stack *a, t_stack *b)
{
	char	*op;

	op = get_next_line(0);
	while (op != NULL)
	{
		if (!execute_op(a, b, op))
		{
			free(op);
			error_exit(a, b);
		}
		free(op);
		op = get_next_line(0);
	}
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;
	t_flag	flag;

	if (argc < 2)
		return (0);
	init_stacks(&a, &b);
	init_flags(&flag);
	validate_args(argv, &flag, &a, &b);
	fill_stack(&a, &b, argv);
	if (has_duplicates(&a))
		error_exit(&a, &b);
	assign_ranks(&a);
	process_input(&a, &b);
	if (is_sorted(&a) && b.size == 0)
		ft_printf(1, "OK\n");
	else
		ft_printf(1, "KO\n");
	free_all(&a, &b);
	return (0);
}
