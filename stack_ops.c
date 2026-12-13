/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:05:04 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:05:04 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	swap_top(t_stack *s)
{
	t_node	*first;
	t_node	*second;

	if (s->size < 2)
		return (0);
	first = pop_front(s);
	second = pop_front(s);
	push_front(s, first);
	push_front(s, second);
	return (1);
}

int	rotate(t_stack *s)
{
	if (s->size < 2)
		return (0);
	push_back(s, pop_front(s));
	return (1);
}

int	rrotate(t_stack *s)
{
	if (s->size < 2)
		return (0);
	push_front(s, pop_back(s));
	return (1);
}

int	move_stack(t_stack *from, t_stack *to)
{
	if (from->size == 0)
		return (0);
	push_front(to, pop_front(from));
	return (1);
}
