/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:04:09 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:04:09 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_data *data)
{
	if (rotate(&data->a))
		record(data, OP_RA);
}

void	rb(t_data *data)
{
	if (rotate(&data->b))
		record(data, OP_RB);
}

void	rr(t_data *data)
{
	int	did_a;
	int	did_b;

	did_a = rotate(&data->a);
	did_b = rotate(&data->b);
	if (did_a || did_b)
		record(data, OP_RR);
}
