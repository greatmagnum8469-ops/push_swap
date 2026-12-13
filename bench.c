/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:02:05 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:02:05 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* นับจำนวน op แต่ละชนิดจาก list ที่ record ไว้ คืนค่าจำนวนรวม */
static long	count_ops(t_data *data, long *counts)
{
	t_op	*cur;
	long	total;
	int		i;

	i = 0;
	while (i < 11)
		counts[i++] = 0;
	total = 0;
	cur = data->op_head;
	while (cur != NULL)
	{
		counts[cur->code]++;
		total++;
		cur = cur->next;
	}
	return (total);
}

static void	bench_line_push(long *counts)
{
	bench_put_str("[bench] ");
	bench_put_pair("sa", counts[OP_SA]);
	bench_put_pair("sb", counts[OP_SB]);
	bench_put_pair("ss", counts[OP_SS]);
	bench_put_pair("pa", counts[OP_PA]);
	bench_put_pair("pb", counts[OP_PB]);
	bench_put_str("\n");
}

static void	bench_line_rotate(long *counts)
{
	bench_put_str("[bench] ");
	bench_put_pair("ra", counts[OP_RA]);
	bench_put_pair("rb", counts[OP_RB]);
	bench_put_pair("rr", counts[OP_RR]);
	bench_put_pair("rra", counts[OP_RRA]);
	bench_put_pair("rrb", counts[OP_RRB]);
	bench_put_pair("rrr", counts[OP_RRR]);
	bench_put_str("\n");
}

/* print_bench: เรียกหลัง sort เสร็จ เฉพาะเมื่อมี flag --bench */
void	print_bench(t_data *data)
{
	long	counts[11];
	long	total;

	total = count_ops(data, counts);
	bench_put_str("[bench] disorder: ");
	bench_put_percent(data->disorder);
	bench_put_str("\n[bench] strategy: ");
	bench_put_strategy(data);
	bench_put_str("\n[bench] total_ops: ");
	bench_put_num(total);
	bench_put_str("\n");
	bench_line_push(counts);
	bench_line_rotate(counts);
}
