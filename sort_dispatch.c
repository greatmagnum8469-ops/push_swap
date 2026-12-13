/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_dispatch.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:04:44 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:04:44 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_strategy	pick_strategy(double disorder)
{
	if (disorder < 0.2)
		return (SIMPLE);
	if (disorder < 0.5)
		return (MEDIUM);
	return (COMPLEX);
}

static void	run_strategy(t_data *data, t_strategy strategy)
{
	if (strategy == SIMPLE)
		sort_simple(data);
	else if (strategy == MEDIUM)
		sort_medium(data);
	else
		sort_complex(data);
}

void	sort_run(t_data *data)
{
	int	n;

	n = data->a.size;
	if (n <= 1 || is_sorted(&data->a))
		return ;
	if (data->type_sort == ADAPTIVE)
		run_strategy(data, pick_strategy(data->disorder));
	else
		run_strategy(data, data->type_sort);
}
