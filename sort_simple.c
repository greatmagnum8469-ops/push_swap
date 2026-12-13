/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:04:50 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:04:50 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Selection sort: O(n^2) operations */
void	sort_simple(t_data *data)
{
	while (data->a.size > 5 && !is_sorted(&data->a))
	{
		rotate_to_top_a(data, find_min_pos(&data->a));
		pb(data);
	}
	if (!is_sorted(&data->a))
		sort_5(data);
	while (data->b.size > 0)
		pa(data);
}
