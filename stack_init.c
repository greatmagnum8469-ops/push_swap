/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:05:01 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:05:01 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_index(t_data *data)
{
	t_node	*cur;
	t_node	*other;
	int		rank;

	cur = data->a.head;
	while (cur != NULL)
	{
		rank = 0;
		other = data->a.head;
		while (other != NULL)
		{
			if (other->num < cur->num)
				rank++;
			other = other->next;
		}
		cur->index = rank;
		cur = cur->next;
	}
}

void	init_stacks(t_data *data)
{
	t_node	*node;

	data->a.head = data->first_node;
	data->a.size = data->len;
	node = data->first_node;
	while (node != NULL && node->next != NULL)
		node = node->next;
	data->a.tail = node;
	data->b.head = NULL;
	data->b.tail = NULL;
	data->b.size = 0;
	data->op_head = NULL;
	data->op_tail = NULL;
	data->first_node = NULL;
	assign_index(data);
}
