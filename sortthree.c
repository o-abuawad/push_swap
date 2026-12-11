/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sortthree.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yahia <yahia@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:37:32 by yahia             #+#    #+#             */
/*   Updated: 2026/12/09 13:32:01 by yahia            ###   ########.fr       */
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
	if (ps->a.size == 3 && ps->a.head->next->next)
		sorter(ps);
}

void	partition_b(t_ps *ps, int pivot, int minind)
{
	int	count;
	int	mid;
	int	to_push;

	mid = minind + (pivot - minind) / 2;
	if (!ps || !ps->a.head || ps->a.size <= 0)
		return ;
	count = ps->a.size;
	to_push = pivot - minind + 1;
	while (count > 0 && to_push > 0)
	{
		if (pivot >= ps->a.head->index)
		{
			pb(ps);
			to_push--;
			if (ps->b.size > 1 && ps->b.head->index < mid)
				rb(ps);
		}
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
