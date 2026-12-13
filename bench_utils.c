/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:03:33 by paprathu          #+#    #+#             */
/*   Updated: 2026/12/07 15:03:33 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* ฟังก์ชันพิมพ์ลง stderr (fd 2) โดยเฉพาะ ใช้เฉพาะ --bench */
void	bench_put_str(const char *s)
{
	int	len;

	len = 0;
	while (s[len] != '\0')
		len++;
	write(2, s, len);
}

void	bench_put_num(long n)
{
	char			buf[20];
	int				i;

	i = 20;
	while (n >= 10)
	{
		buf[--i] = n % 10 + '0';
		n /= 10;
	}
	buf[--i] = n + '0';
	write(2, buf + i, 20 - i);
}

/* พิมพ์ "ชื่อ: จำนวน " เช่น "sa: 0 " */
void	bench_put_pair(const char *name, long n)
{
	bench_put_str(name);
	bench_put_str(": ");
	bench_put_num(n);
	bench_put_str(" ");
}

/*
** พิมพ์ disorder เป็นเปอร์เซ็นต์ทศนิยม 2 ตำแหน่ง เช่น 49.93%
** ทำเป็นเลขจำนวนเต็ม (x10000 ปัดเศษ) เพราะไม่มี printf ให้ใช้
*/
void	bench_put_percent(double disorder)
{
	long	scaled;

	scaled = (long)(disorder * 10000.0 + 0.5);
	bench_put_num(scaled / 100);
	bench_put_str(".");
	if (scaled % 100 < 10)
		bench_put_str("0");
	bench_put_num(scaled % 100);
	bench_put_str("%");
}
