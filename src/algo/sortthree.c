/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sortthree.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yahia <yahia@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:37:32 by yahia             #+#    #+#             */
/*   Updated: 2026/12/01 07:37:00 by oabu-awa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sorter(t_ps *ps)
{
	int	first;
	int	second;
	int	third;

	first = ps->a.head->index;
	second = ps->a.head->next->index;
	third = ps->a.head->next->next->index;
	if (first > second && first > third)
	{
		ra(ps);
		if (ps->a.head->index > ps->a.head->next->index)
			sa(ps);
	}
	else if (second > first && second > third)
	{
		rra(ps);
		if (ps->a.head->index > ps->a.head->next->index)
			sa(ps);
	}
	else if (first > second)
		sa(ps);
}

void	sortthree(t_ps *ps)
{
	if (!ps || ps->a.size < 2 || !ps->a.head || !ps->a.head->next)
		return ;
	if (ps->a.size == 2)
	{
		if (ps->a.head->index > ps->a.head->next->index)
			sa(ps);
		return ;
	}
	if (ps->a.size >= 3 && ps->a.head->next->next)
		sorter(ps);
}

void	partition_b(t_ps *ps, int pivot)
{
	int	count;

	if (!ps || !ps->a.head || ps->a.size <= 0)
		return ;
	count = ps->a.size;
	while (count > 0)
	{
		if (pivot > ps->a.head->index)
			pb(ps);
		else
			ra(ps);
		count--;
	}
}

int	getpivot(int maxind, int minind)
{
	if (maxind < minind)
		return (minind);
	return (minind + (maxind - minind) / 2);
}
