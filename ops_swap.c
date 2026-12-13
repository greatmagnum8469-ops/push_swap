/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:04:11 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:04:11 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sa(t_data *data)
{
	if (swap_top(&data->a))
		record(data, OP_SA);
}

/* sb: สลับ 2 ตัวบนสุดของ B */
void	sb(t_data *data)
{
	if (swap_top(&data->b))
		record(data, OP_SB);
}

void	ss(t_data *data)
{
	int	did_a;
	int	did_b;

	did_a = swap_top(&data->a);
	did_b = swap_top(&data->b);
	if (did_a || did_b)
		record(data, OP_SS);
}
