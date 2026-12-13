/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:04:47 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:04:47 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_chunk_size(int n)
{
	int	root;

	root = 1;
	while (root * root < n)
		root++;
	return (root * 3 / 2);
}

static void	push_to_b(t_data *data, int chunk)
{
	int	pushed;

	pushed = 0;
	while (data->a.size > 0)
	{
		if (data->a.head->index <= pushed)
		{
			pb(data);
			if (data->a.size > 1 && data->a.head->index > pushed + 1 + chunk)
				rr(data);
			else
				rb(data);
			pushed++;
		}
		else if (data->a.head->index <= pushed + chunk)
		{
			pb(data);
			pushed++;
		}
		else
			ra(data);
	}
}

static void	push_max_pair(t_data *data, int max_idx, int pos)
{
	int	got_second;

	got_second = 0;
	while (data->b.head->index != max_idx)
	{
		if (!got_second && data->b.head->index == max_idx - 1)
		{
			pa(data);
			got_second = 1;
		}
		else if (pos <= data->b.size / 2)
			rb(data);
		else
			rrb(data);
	}
	pa(data);
	if (got_second)
		sa(data);
}

static void	push_to_a(t_data *data)
{
	int	pos;

	while (data->b.size > 0)
	{
		pos = find_max_pos(&data->b);
		push_max_pair(data, data->b.size - 1, pos);
	}
}

/* Chunk sort: ~sqrt(n) chunks, O(n * sqrt(n)) operations */
void	sort_medium(t_data *data)
{
	if (is_sorted(&data->a))
		return ;
	if (data->a.size <= 5)
	{
		sort_5(data);
		return ;
	}
	push_to_b(data, get_chunk_size(data->a.size));
	push_to_a(data);
}
