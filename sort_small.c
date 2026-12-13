/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:04:56 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:04:56 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_2(t_data *data)
{
	if (data->a.size < 2)
		return ;
	if (data->a.head->num > data->a.head->next->num)
		sa(data);
}

static void	apply_case(t_data *data, int x, int y, int z)
{
	if (x > y && x > z)
		ra(data);
	else if (y > x && y > z)
		rra(data);
	if (data->a.head->num > data->a.head->next->num)
		sa(data);
}

static void	sort_3(t_data *data)
{
	int	x;
	int	y;
	int	z;

	if (data->a.size < 3)
	{
		sort_2(data);
		return ;
	}
	x = data->a.head->num;
	y = data->a.head->next->num;
	z = data->a.head->next->next->num;
	apply_case(data, x, y, z);
}

void	sort_5(t_data *data)
{
	if (is_sorted(&data->a))
		return ;
	if (data->a.size <= 3)
	{
		sort_3(data);
		return ;
	}
	while (data->a.size > 3)
	{
		rotate_to_top_a(data, find_min_pos(&data->a));
		pb(data);
	}
	if (!is_sorted(&data->a))
		sort_3(data);
	while (data->b.size > 0)
		pa(data);
}
