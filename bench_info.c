/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_info.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:02:53 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:02:53 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static const char	*strategy_name(t_strategy strategy)
{
	if (strategy == SIMPLE)
		return ("Simple");
	if (strategy == MEDIUM)
		return ("Medium");
	if (strategy == COMPLEX)
		return ("Complex");
	return ("Adaptive");
}

static const char	*strategy_class(t_strategy strategy)
{
	if (strategy == SIMPLE)
		return ("O(n^2)");
	if (strategy == MEDIUM)
		return ("O(n\xe2\x88\x9an)");
	return ("O(n log n)");
}

/*
** บรรทัด strategy: "Adaptive / O(n√n)"
** ถ้าเป็น adaptive ให้แสดงคลาสของวิธีที่ถูกเลือกจริงจาก disorder
*/
void	bench_put_strategy(t_data *data)
{
	t_strategy	used;

	used = data->type_sort;
	if (used == ADAPTIVE)
		used = pick_strategy(data->disorder);
	bench_put_str(strategy_name(data->type_sort));
	bench_put_str(" / ");
	bench_put_str(strategy_class(used));
}
