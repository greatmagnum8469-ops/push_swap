/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:04:41 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:04:41 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bits(int size)
{
	int	max_num;
	int	max_bits;

	max_num = size - 1;
	max_bits = 0;
	while ((max_num >> max_bits) != 0)
		max_bits++;
	return (max_bits);
}

static void	partition_a(t_data *data, int bit)
{
	int	i;
	int	size;

	i = 0;
	size = data->a.size;
	while (i < size)
	{
		if (((data->a.head->index >> bit) & 1) == 0)
			pb(data);
		else
			ra(data);
		i++;
	}
}

static void	partition_b(t_data *data, int next_bit, int max_bits)
{
	int	i;
	int	size;

	i = 0;
	size = data->b.size;
	while (i < size)
	{
		if (next_bit < max_bits && ((data->b.head->index >> next_bit) & 1) == 1)
			pa(data);
		else if (next_bit < max_bits)
			rb(data);
		else
			pa(data);
		i++;
	}
}

/* Radix sort: LSD binary with B-side lookahead partitioning, O(n log n) */
void	sort_complex(t_data *data)
{
	int	bit;
	int	max_bits;

	if (is_sorted(&data->a))
		return ;
	if (data->a.size <= 5)
	{
		sort_5(data);
		return ;
	}
	max_bits = get_max_bits(data->a.size);
	bit = 0;
	while (bit < max_bits)
	{
		partition_a(data, bit);
		partition_b(data, bit + 1, max_bits);
		bit++;
	}
	while (data->b.size > 0)
		pa(data);
}
