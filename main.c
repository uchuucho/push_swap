/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 11:28:28 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/30 15:13:51 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
	if (is_sorted(&a))
		return (free_all(&a, &b), 0);
	assign_ranks(&a);
	run(&a, &b, &flag);
	free_all(&a, &b);
	return (0);
}
