/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_push.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:03:52 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:03:52 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_data *data)
{
	if (move_stack(&data->b, &data->a))
		record(data, OP_PA);
}

void	pb(t_data *data)
{
	if (move_stack(&data->a, &data->b))
		record(data, OP_PB);
}
