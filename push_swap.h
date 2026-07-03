/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 16:02:47 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/29 22:08:32 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# define SIMPLE 0
# define MEDIUM 1
# define COMPLEX 2
# define ADAPTIVE 3

# include <unistd.h>
# include <stdlib.h>
# include "libft/libft.h"
# include "ft_printf/ft_printf.h"
# include "get_next_line/get_next_line.h"

typedef struct s_node
{
	int				val;
	int				rank;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	int		size;
	t_node	*top;
	t_node	*bottom;
}	t_stack;

typedef struct s_flag
{
	int	strategy;
	int	bench;
	int	complexity;
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
}	t_flag;

/* --- Validate ---*/
int		is_valid_flag(char *flag);
int		overflow_check(char *str, size_t is_negative);
int		is_valid_int(char *str);
void	set_strategy(char **argv, t_flag *flag, size_t i);
void	validate_args(char **argv, t_flag *flags, t_stack *a, t_stack *b);

/*--- Validate_utils ---*/
int		char_in(char *str, char c);
int		has_duplicates(t_stack *a);
void	validate_nums(char **argv, t_stack *a, t_stack *b, size_t i);
int		total_ops_count(t_flag *flag);
void	free_split(char	**nums);

/*--- Strategy_selection ---*/
double	disorder(t_stack *a);
void	select_strategy(t_stack *a, t_stack *b, t_flag *flag, double dis);
void	get_strategy_strings(t_flag *flag, char **strategy, char **complexity);
void	print_bench(t_flag *flag, double dis);

/*--- Stack_Utils ---*/
void	free_node(t_node *node);
void	free_stack(t_stack *s);
int		is_sorted(t_stack *a);
void	free_all(t_stack *a, t_stack *b);

/*--- Stack_init ---*/
void	init_stacks(t_stack *a, t_stack *b);
void	init_flags(t_flag *flag);
t_node	*create_node(int val);
void	append(t_stack *a, t_stack *b, int num);
void	fill_stack(t_stack *a, t_stack *b, char **argv);

/*---Sort_small---*/
void	sort2(t_stack *a, t_flag *flag);
void	sort3(t_stack *a, t_flag *flag);
void	sort4(t_stack *a, t_stack *b, t_flag *flag);
void	sort5(t_stack *a, t_stack *b, t_flag *flag);
void	less_than_5(t_stack *a, t_stack *b, t_flag *flag);

/*--- Sort_simple ---*/
void	simple_algo(t_stack *a, t_stack *b, t_flag *flag);

/*--- Sort_medium ---*/
void	push_phase(t_stack *a, t_stack *b, t_flag *flag);
void	pull_phase(t_stack *a, t_stack *b, t_flag *flag);
void	rotate_to_min(t_stack *a, t_flag *flag);
void	turk_algo(t_stack *a, t_stack *b, t_flag *flag);

/*--- Sort_Medium_moves ---*/
t_node	*target_finding_in_b(t_node *node, t_stack *b);
t_node	*target_finding_in_a(t_node *node, t_stack *a);
void	bring_to_top_a(t_node *node, t_stack *a, t_flag *flag);
void	bring_to_top_b(t_node *target, t_stack *b, t_flag *flag);
void	rotate_both(t_node *node, t_stack *a, t_stack *b, t_flag *flag);

/*--- Sort_Medium_cost ---*/
int		get_position(t_node *node, t_stack *s);
int		rotation_cost(int pos, int size);
int		is_forward(int pos, int size);
int		cost_calculation(t_node *node, t_stack *a, t_stack *b);
t_node	*find_cheapest(t_stack *a, t_stack *b);

/*--- Sort_Complex ---*/
void	radix_algo(t_stack *a, t_stack *b, t_flag *flag);

/*--- Run_algorithms ---*/
void	run_simple(t_stack *a, t_stack *b, t_flag *flag);
void	run_medium(t_stack *a, t_stack *b, t_flag *flag);
void	run_complex(t_stack *a, t_stack *b, t_flag *flag);
void	run_adaptive(t_stack *a, t_stack *b, t_flag *flag, double dis);
void	run(t_stack *a, t_stack *b, t_flag *flag);

/*--- Ranks ---*/
void	copy_to_array(int *arr, t_stack *a);
void	sort_array(int *arr, int size);
void	find_rank(int *arr, t_stack *a);
void	assign_ranks(t_stack *a);

/*--- OPS_swap ---*/
void	swap(t_stack *s);
void	sa(t_stack *a, t_flag *flag);
void	sb(t_stack *b, t_flag *flag);
void	ss(t_stack *a, t_stack *b, t_flag *flag);

/*--- OPS_rrotate ---*/
void	reverse_rotate(t_stack *s);
void	rra(t_stack *a, t_flag *flag);
void	rrb(t_stack *b, t_flag *flag);
void	rrr(t_stack *a, t_stack *b, t_flag *flag);

/*--- OPS_rotate ---*/
void	rotate(t_stack *s);
void	ra(t_stack *a, t_flag *flag);
void	rb(t_stack *b, t_flag *flag);
void	rr(t_stack *a, t_stack *b, t_flag *flag);

/*--- OPS_push ---*/
void	transfer_top(t_stack *src, t_stack *dest);
void	pa(t_stack *a, t_stack *b, t_flag *flag);
void	pb(t_stack *a, t_stack *b, t_flag *flag);

/*--- Error_handling ---*/
void	error_exit(t_stack *a, t_stack *b);

/*--- Checker_bonus ---*/
int		is_op(char *op, char *name);
int		execute_op2(t_stack *a, t_stack *b, char *op);
int		execute_op(t_stack *a, t_stack *b, char *op);
void	process_input(t_stack *a, t_stack *b);

#endif
