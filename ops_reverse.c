/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_reverse.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:04:01 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:04:01 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rra(t_data *data)
{
	if (rrotate(&data->a))
		record(data, OP_RRA);
}

void	rrb(t_data *data)
{
	if (rrotate(&data->b))
		record(data, OP_RRB);
}

void	rrr(t_data *data)
{
	int	did_a;
	int	did_b;

	did_a = rrotate(&data->a);
	did_b = rrotate(&data->b);
	if (did_a || did_b)
		record(data, OP_RRR);
}
