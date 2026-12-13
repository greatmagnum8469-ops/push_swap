/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:03:38 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:03:38 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc < 2)
		return (0);
	if (get_data(argc, argv, &data) == 0)
		return (1);
	init_stacks(&data);
	sort_run(&data);
	print_ops(&data);
	if (data.bench == 1)
		print_bench(&data);
	if (data.is_print_ab == 1)
		print_stack(data.a.head, data.b.head);
	free_all(&data);
	return (0);
}
