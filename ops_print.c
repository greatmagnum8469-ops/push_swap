/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_print.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:03:49 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:03:49 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static const char	*op_name(t_op_code code)
{
	if (code == OP_SA)
		return ("sa\n");
	if (code == OP_SB)
		return ("sb\n");
	if (code == OP_SS)
		return ("ss\n");
	if (code == OP_PA)
		return ("pa\n");
	if (code == OP_PB)
		return ("pb\n");
	if (code == OP_RA)
		return ("ra\n");
	if (code == OP_RB)
		return ("rb\n");
	if (code == OP_RR)
		return ("rr\n");
	if (code == OP_RRA)
		return ("rra\n");
	if (code == OP_RRB)
		return ("rrb\n");
	return ("rrr\n");
}

void	print_ops(t_data *data)
{
	t_op		*cur;
	const char	*name;
	int			len;

	cur = data->op_head;
	while (cur != NULL)
	{
		name = op_name(cur->code);
		len = 0;
		while (name[len] != '\0')
			len++;
		write(1, name, len);
		cur = cur->next;
	}
}
