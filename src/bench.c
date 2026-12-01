/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-awa <oabu-awa@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 07:38:00 by oabu-awa          #+#    #+#             */
/*   Updated: 2026/12/01 08:05:00 by oabu-awa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	putstr_err(const char *s)
{
	int	len;

	if (!s)
		return ;
	len = 0;
	while (s[len])
		len++;
	write(2, s, len);
}

static void	putnbr_err(int n)
{
	char	c;

	if (n < 0)
	{
		write(2, "-", 1);
		if (n == -2147483648)
		{
			write(2, "2147483648", 10);
			return ;
		}
		n = -n;
	}
	if (n >= 10)
		putnbr_err(n / 10);
	c = (n % 10) + '0';
	write(2, &c, 1);
}

static void	putpct_err(double ratio)
{
	int	scaled;
	int	whole;
	int	frac;

	scaled = (int)(ratio * 10000.0 + 0.5);
	whole = scaled / 100;
	frac = scaled % 100;
	putnbr_err(whole);
	write(2, ".", 1);
	if (frac < 10)
		write(2, "0", 1);
	putnbr_err(frac);
	write(2, "%\n", 2);
}

static void	print_bench_ops(t_ps *ps)
{
	putstr_err("[bench] sa: ");
	putnbr_err(ps->bench.sa);
	putstr_err(" sb: ");
	putnbr_err(ps->bench.sb);
	putstr_err(" ss: ");
	putnbr_err(ps->bench.ss);
	putstr_err(" pa: ");
	putnbr_err(ps->bench.pa);
	putstr_err(" pb: ");
	putnbr_err(ps->bench.pb);
	putstr_err("\n[bench] ra: ");
	putnbr_err(ps->bench.ra);
	putstr_err(" rb: ");
	putnbr_err(ps->bench.rb);
	putstr_err(" rr: ");
	putnbr_err(ps->bench.rr);
	putstr_err(" rra: ");
	putnbr_err(ps->bench.rra);
	putstr_err(" rrb: ");
	putnbr_err(ps->bench.rrb);
	putstr_err(" rrr: ");
	putnbr_err(ps->bench.rrr);
	write(2, "\n", 1);
}

void	print_bench(t_ps *ps)
{
	if (!ps)
		return ;
	putstr_err("[bench] disorder: ");
	putpct_err(ps->bench.disorder);
	putstr_err("[bench] strategy: ");
	putstr_err(ps->bench.strategy);
	write(2, "\n", 1);
	putstr_err("[bench] total_ops: ");
	putnbr_err(ps->bench.total);
	write(2, "\n", 1);
	print_bench_ops(ps);
}
