/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-awa <oabu-awa@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 11:02:52 by oabu-awa          #+#    #+#             */
/*   Updated: 2026/12/01 07:38:00 by oabu-awa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	init_ps(t_ps *ps)
{
	ps->a.head = NULL;
	ps->a.size = 0;
	ps->b.head = NULL;
	ps->b.size = 0;
	ps->opt.mode = ADAPTIVE;
	ps->opt.mode_set = 0;
	ps->opt.bench = 0;
	ps->bench.disorder = 0.0;
	ps->bench.strategy = "Adaptive";
	ps->bench.total = 0;
	ps->bench.sa = 0;
	ps->bench.sb = 0;
	ps->bench.ss = 0;
	ps->bench.pa = 0;
	ps->bench.pb = 0;
	ps->bench.ra = 0;
	ps->bench.rb = 0;
	ps->bench.rr = 0;
	ps->bench.rra = 0;
	ps->bench.rrb = 0;
	ps->bench.rrr = 0;
}

static void	do_algo(t_ps *ps)
{
	if (ps->opt.mode == SIMPLE)
	{
		ps->bench.strategy = "Simple / O(n^2)";
		selection_sort(ps);
	}
	else if (ps->opt.mode == MEDIUM)
	{
		ps->bench.strategy = "Medium / O(n*sqrt(n))";
		medium_sort(ps);
	}
	else if (ps->opt.mode == COMPLEX)
	{
		ps->bench.strategy = "Complex / O(n log n)";
		complex_sort(ps);
	}
	else
		adaptive_sort(ps);
}

int	main(int argc, char **argv)
{
	t_ps	ps;

	if (argc < 2)
		return (0);
	init_ps(&ps);
	if (!parse_args(argc, argv, &ps))
		display_error(&ps);
	ps.bench.disorder = compute_disorder(&ps.a);
	do_algo(&ps);
	if (ps.opt.bench)
		print_bench(&ps);
	free_stack(&ps.a);
	free_stack(&ps.b);
	return (0);
}
