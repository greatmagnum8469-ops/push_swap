/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:13:40 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/09 15:13:40 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

/* ENUMS */
typedef enum e_strategy
{
	NONE,
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;

typedef enum e_op_code
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR
}	t_op_code;

/* STRUCTS */
typedef struct s_node
{
	struct s_node	*next;
	struct s_node	*prev;
	int				index;
	int				num;
}	t_node;

typedef struct s_stack
{
	t_node	*head;
	t_node	*tail;
	int		size;
}	t_stack;

typedef struct s_op
{
	struct s_op	*next;
	struct s_op	*prev;
	t_op_code	code;
}	t_op;

typedef struct s_data
{
	t_stack		a;
	t_stack		b;
	t_op		*op_head;
	t_op		*op_tail;
	t_node		*first_node;
	double		disorder;
	long		num_not_sort;
	t_strategy	type_sort;
	int			is_print_ab;
	int			bench;
	int			len;
}	t_data;

/* PARSE & MEMORY (parse.c, parse_utils.c) */
int			get_data(int argc, char **argv, t_data *data);
int			is_equal(char *dest, char *src);
int			getnum(char **argv, long *ans, long *t);
int			add_new_node(t_data *data, int newdata);

/* STACK PRIMITIVES (stack_utils.c, stack_ops.c) */
void		push_front(t_stack *s, t_node *n);
void		push_back(t_stack *s, t_node *n);
t_node		*pop_front(t_stack *s);
t_node		*pop_back(t_stack *s);
int			swap_top(t_stack *s);
int			rotate(t_stack *s);
int			rrotate(t_stack *s);
int			move_stack(t_stack *from, t_stack *to);

/* OPERATIONS (ops_*.c) */
void		sa(t_data *data);
void		sb(t_data *data);
void		ss(t_data *data);
void		pa(t_data *data);
void		pb(t_data *data);
void		ra(t_data *data);
void		rb(t_data *data);
void		rr(t_data *data);
void		rra(t_data *data);
void		rrb(t_data *data);
void		rrr(t_data *data);

/* OP LOG & CLEANUP (ops_log.c, ops_print.c) */
void		record(t_data *data, t_op_code code);
void		free_ops(t_data *data);
void		free_all(t_data *data);
void		print_ops(t_data *data);

/* INIT & PRINT STACK (stack_init.c, stack_print.c) */
void		init_stacks(t_data *data);
void		assign_index(t_data *data);
void		print_stack(t_node *a, t_node *b);

/* SORT HELPERS (sort_utils.c, sort_small.c) */
int			is_sorted(t_stack *a);
int			find_min_pos(t_stack *stack);
int			find_max_pos(t_stack *stack);
void		rotate_to_top_a(t_data *data, int pos);
void		rotate_to_top_b(t_data *data, int pos);
void		sort_5(t_data *data);

/* SORT ALGORITHMS (sort_simple.c, sort_medium.c, sort_complex.c) */
void		sort_simple(t_data *data);
void		sort_medium(t_data *data);
void		sort_complex(t_data *data);

/* DISPATCHER (sort_dispatch.c) */
t_strategy	pick_strategy(double disorder);
void		sort_run(t_data *data);

/* BENCH (bench.c, bench_info.c, bench_utils.c) */
void		print_bench(t_data *data);
void		bench_put_strategy(t_data *data);
void		bench_put_str(const char *s);
void		bench_put_num(long n);
void		bench_put_pair(const char *name, long n);
void		bench_put_percent(double disorder);

#endif
