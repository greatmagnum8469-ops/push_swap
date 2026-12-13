/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:04:17 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:04:17 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_node	*creat_node(int newdata)
{
	t_node	*node_now;

	node_now = malloc(sizeof(t_node));
	if (node_now == NULL)
	{
		free(node_now);
		return (NULL);
	}
	(*node_now).next = NULL;
	(*node_now).prev = NULL;
	(*node_now).num = newdata;
	return (node_now);
}

static int	check_all_node(t_data *data, t_node **node_now, t_node *new_node)
{
	while ((*node_now) != NULL)
	{
		if ((*new_node).num == (**node_now).num)
		{
			free(new_node);
			return (0);
		}
		if ((*new_node).num < (**node_now).num)
			(*data).num_not_sort += 1;
		if ((**node_now).next == NULL)
			return (1);
		*node_now = (**node_now).next;
	}
	return (1);
}

int	add_new_node(t_data *data, int newdata)
{
	t_node	*node_now;
	t_node	*new_node;

	node_now = (*data).first_node;
	new_node = creat_node(newdata);
	if (new_node == NULL)
		return (0);
	if (node_now != NULL)
	{
		if (check_all_node(data, &node_now, new_node) == 0)
			return (0);
		(*node_now).next = new_node;
		(*new_node).prev = node_now;
	}
	else
		(*data).first_node = new_node;
	(*data).len += 1;
	return (1);
}

int	getnum(char **argv, long *ans, long *t)
{
	if (**argv == '-' || **argv == '+')
	{
		if (**argv == '-')
			*t *= -1;
		(*argv) += 1;
	}
	if (!(**argv <= '9' && **argv >= '0'))
		return (0);
	while (**argv <= '9' && **argv >= '0')
	{
		if (!((*ans) * (*t) >= -2147483648 && (*ans) * (*t) <= 2147483647))
			return (0);
		*ans *= 10;
		*ans += **argv - '0';
		(*argv) += 1;
	}
	if (**argv != ' ' && **argv != '\0')
		return (0);
	if (!((*ans) * (*t) >= -2147483648 && (*ans) * (*t) <= 2147483647))
		return (0);
	*ans *= *t;
	return (1);
}

int	is_equal(char *dest, char *src)
{
	while (*dest || *src)
	{
		if (!(*dest) || !(*src) || *dest != *src)
			return (0);
		dest++;
		src++;
	}
	return (1);
}
