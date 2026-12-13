/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:04:59 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:04:59 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_stack *a)
{
	t_node	*node;
	int		i;

	node = a->head;
	i = 1;
	while (i < a->size)
	{
		if (node->num > node->next->num)
			return (0);
		node = node->next;
		i++;
	}
	return (1);
}

int	find_min_pos(t_stack *stack)
{
	t_node	*node;
	int		i;
	int		pos;
	int		min;

	if (stack->size == 0)
		return (-1);
	node = stack->head;
	min = node->num;
	pos = 0;
	i = 0;
	while (i < stack->size)
	{
		if (node->num < min)
		{
			min = node->num;
			pos = i;
		}
		node = node->next;
		i++;
	}
	return (pos);
}

int	find_max_pos(t_stack *stack)
{
	t_node	*node;
	int		i;
	int		pos;
	int		max;

	if (stack->size == 0)
		return (-1);
	node = stack->head;
	max = node->num;
	pos = 0;
	i = 0;
	while (i < stack->size)
	{
		if (node->num > max)
		{
			max = node->num;
			pos = i;
		}
		node = node->next;
		i++;
	}
	return (pos);
}

void	rotate_to_top_a(t_data *data, int pos)
{
	int	size;

	size = data->a.size;
	if (pos <= size / 2)
	{
		while (pos > 0)
		{
			ra(data);
			pos--;
		}
	}
	else
	{
		pos = size - pos;
		while (pos > 0)
		{
			rra(data);
			pos--;
		}
	}
}

void	rotate_to_top_b(t_data *data, int pos)
{
	int	size;

	size = data->b.size;
	if (pos <= size / 2)
	{
		while (pos > 0)
		{
			rb(data);
			pos--;
		}
	}
	else
	{
		pos = size - pos;
		while (pos > 0)
		{
			rrb(data);
			pos--;
		}
	}
}
