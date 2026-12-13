/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_print.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:05:07 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:05:07 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	block_testcase_num(int *num, int *len)
{
	if (*num == -2147483648)
	{
		write(1, "-2147483648", 11);
		*len += 11;
		return (0);
	}
	if (*num < 0)
	{
		*num *= -1;
		*len += 1;
		write(1, "-", 1);
	}
	if (*num == 0)
	{
		write(1, "0", 1);
		*len += 1;
		return (0);
	}
	return (1);
}

static void	print_num_recure(int num, int div, int *len)
{
	char	c;

	if (div < 1000000000 && num >= div * 10)
	{
		if (len != NULL)
			*len += 1;
		print_num_recure(num, div * 10, len);
	}
	c = ((num / div) % 10) + '0';
	write(1, &c, 1);
}

static void	print_num(int num)
{
	int	len;

	len = 0;
	if (block_testcase_num(&num, &len) == 1)
	{
		len += 1;
		print_num_recure(num, 1, &len);
	}
	while (len < 12)
	{
		len++;
		write(1, " ", 1);
	}
	write(1, "| ", 2);
}

static void	print_sort_table_recure(t_node *a, t_node *b)
{
	if (a == NULL && b == NULL)
		return ;
	if (a != NULL && b == NULL)
		print_sort_table_recure((*a).next, NULL);
	if (a == NULL && b != NULL)
		print_sort_table_recure(NULL, (*b).next);
	if (a != NULL && b != NULL)
		print_sort_table_recure((*a).next, (*b).next);
	if (a != NULL)
		print_num((*a).num);
	else
		write(1, "   | ", 5);
	if (b != NULL)
		print_num((*b).num);
	write(1, "\n", 1);
}

void	print_stack(t_node *a, t_node *b)
{
	write(1, "=========================\n", 26);
	print_sort_table_recure(a, b);
	write(1, "=========================\n", 26);
	write(1, "      a     |     b      \n", 26);
}
