/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:04:14 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:04:14 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	read_all_num(char *argv, t_data *data)
{
	long	ans;
	long	t;

	if (*argv == '\0')
		return (0);
	while (*argv != '\0')
	{
		t = 1;
		ans = 0;
		while (*argv == ' ')
			argv += 1;
		if (getnum(&argv, &ans, &t) == 0)
			return (0);
		else if (add_new_node(data, ans) == 0)
			return (0);
		while (*argv == ' ')
			argv += 1;
	}
	return (1);
}

static void	reset_data(t_data *data)
{
	t_node	*node_now;
	t_node	*node_pre;

	node_pre = (*data).first_node;
	if (node_pre == NULL)
		return ;
	node_now = (*node_pre).next;
	while (node_pre != NULL)
	{
		free(node_pre);
		node_pre = node_now;
		if (node_pre == NULL)
			return ;
		node_now = (*node_now).next;
	}
}

static int	read_flag(char *argv, t_data *data)
{
	if (is_equal(argv, "simple") == 1 && (*data).type_sort == NONE)
		(*data).type_sort = SIMPLE;
	else if (is_equal(argv, "medium") == 1 && (*data).type_sort == NONE)
		(*data).type_sort = MEDIUM;
	else if (is_equal(argv, "complex") == 1 && (*data).type_sort == NONE)
		(*data).type_sort = COMPLEX;
	else if (is_equal(argv, "adaptive") == 1 && (*data).type_sort == NONE)
		(*data).type_sort = ADAPTIVE;
	else if (is_equal(argv, "bench") == 1 && (*data).bench == 0)
		(*data).bench = 1;
	else if (is_equal(argv, "print-stack") == 1 && (*data).is_print_ab == 0)
		(*data).is_print_ab = 1;
	else
		return (0);
	return (1);
}

static int	get_all_flag(char **argv, t_data *data)
{
	while (*argv != NULL)
	{
		if (**argv == '-' && *((*argv) + 1) == '-')
		{
			if (read_flag((*argv) + 2, data) == 0)
			{
				reset_data(data);
				return (0);
			}
		}
		else if (read_all_num((*argv), data) == 0)
		{
			reset_data(data);
			return (0);
		}
		argv++;
	}
	(*data).disorder = 0.0;
	if ((*data).len > 1)
		(*data).disorder = (double)(*data).num_not_sort
			/ ((double)(*data).len * ((*data).len - 1) / 2);
	return (1);
}

int	get_data(int argc, char **argv, t_data	*data)
{
	if (argc < 2)
		return (0);
	(*data).type_sort = NONE;
	(*data).bench = 0;
	(*data).is_print_ab = 0;
	(*data).len = 0;
	(*data).num_not_sort = 0;
	(*data).first_node = NULL;
	if (get_all_flag(argv + 1, data) == 0)
	{
		write(2, "Error\n", 6);
		return (0);
	}
	if ((*data).type_sort == NONE)
		(*data).type_sort = ADAPTIVE;
	return (1);
}
