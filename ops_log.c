/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_log.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:03:46 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:03:46 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	record(t_data *data, t_op_code code)
{
	t_op	*op;

	op = malloc(sizeof(t_op));
	if (op == NULL)
	{
		free_all(data);
		write(2, "Error\n", 6);
		exit(1);
	}
	op->code = code;
	op->next = NULL;
	op->prev = data->op_tail;
	if (data->op_tail != NULL)
		data->op_tail->next = op;
	else
		data->op_head = op;
	data->op_tail = op;
}

void	free_ops(t_data *data)
{
	t_op	*cur;
	t_op	*next;

	cur = data->op_head;
	while (cur != NULL)
	{
		next = cur->next;
		free(cur);
		cur = next;
	}
	data->op_head = NULL;
	data->op_tail = NULL;
}

static void	free_stack(t_stack *s)
{
	t_node	*cur;
	t_node	*next;

	cur = s->head;
	while (cur != NULL)
	{
		next = cur->next;
		free(cur);
		cur = next;
	}
	s->head = NULL;
	s->tail = NULL;
	s->size = 0;
}

void	free_all(t_data *data)
{
	free_stack(&data->a);
	free_stack(&data->b);
	free_ops(data);
}
