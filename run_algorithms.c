/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_algorithms.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 15:27:22 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/29 21:42:34 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	run_complex(t_stack *a, t_stack *b, t_flag *flag)
{
	radix_algo(a, b, flag);
}

void	run_medium(t_stack *a, t_stack *b, t_flag *flag)
{
	turk_algo(a, b, flag);
}

void	run_simple(t_stack *a, t_stack *b, t_flag *flag)
{
	simple_algo(a, b, flag);
}

void	run_adaptive(t_stack *a, t_stack *b, t_flag *flag, double dis)
{
	if (dis < 0.2)
	{
		flag->complexity = SIMPLE;
		run_simple(a, b, flag);
	}
	else if (dis < 0.5)
	{
		flag->complexity = MEDIUM;
		run_medium(a, b, flag);
	}
	else
	{
		flag->complexity = COMPLEX;
		run_complex(a, b, flag);
	}
}

void	run(t_stack *a, t_stack *b, t_flag *flag)
{
	double	dis;

	dis = disorder(a);
	if (!is_sorted(a))
		select_strategy(a, b, flag, dis);
	if (flag->bench)
		print_bench(flag, dis);
}
