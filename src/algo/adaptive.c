/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-awa <oabu-awa@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 07:37:00 by oabu-awa          #+#    #+#             */
/*   Updated: 2026/12/01 07:37:00 by oabu-awa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	adaptive_sort(t_ps *ps)
{
	double	disorder;

	if (!ps)
		return ;
	disorder = compute_disorder(&ps->a);
	ps->bench.disorder = disorder;
	if (disorder < 0.2)
	{
		ps->bench.strategy = "Adaptive / O(n^2)";
		selection_sort(ps);
	}
	else if (disorder < 0.5)
	{
		ps->bench.strategy = "Adaptive / O(n*sqrt(n))";
		medium_sort(ps);
	}
	else
	{
		ps->bench.strategy = "Adaptive / O(n log n)";
		complex_sort(ps);
	}
}
