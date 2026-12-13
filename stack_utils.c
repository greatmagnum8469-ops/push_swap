/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:05:10 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:05:10 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_front(t_stack *s, t_node *n)
{
	n->prev = NULL;
	n->next = s->head;
	if (s->head != NULL)
		s->head->prev = n;
	else
		s->tail = n;
	s->head = n;
	s->size++;
}

void	push_back(t_stack *s, t_node *n)
{
	n->next = NULL;
	n->prev = s->tail;
	if (s->tail != NULL)
		s->tail->next = n;
	else
		s->head = n;
	s->tail = n;
	s->size++;
}

t_node	*pop_front(t_stack *s)
{
	t_node	*n;

	n = s->head;
	s->head = n->next;
	if (s->head != NULL)
		s->head->prev = NULL;
	else
		s->tail = NULL;
	s->size--;
	n->next = NULL;
	n->prev = NULL;
	return (n);
}

t_node	*pop_back(t_stack *s)
{
	t_node	*n;

	n = s->tail;
	s->tail = n->prev;
	if (s->tail != NULL)
		s->tail->next = NULL;
	else
		s->head = NULL;
	s->size--;
	n->next = NULL;
	n->prev = NULL;
	return (n);
}
