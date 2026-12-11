/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yahia <yahia@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:37:32 by yahia             #+#    #+#             */
/*   Updated: 2026/12/09 13:33:00 by yahia            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	arrange(int *maxind, int *minind, t_stack *a)
{
	t_node	*curr;

	if (!maxind || !minind || !a || !a->head)
		return ;
	curr = a->head;
	*maxind = a->head->index;
	*minind = a->head->index;
	while (curr)
	{
		if (curr->index > *maxind)
			*maxind = curr->index;
		if (curr->index < *minind)
			*minind = curr->index;
		curr = curr->next;
	}
}

void	complex_sort(t_ps *ps)
{
	int	pivot;
	int	maxind;
	int	minind;

	maxind = 0;
	minind = 0;
	if (!ps || ps->a.size < 2 || is_sorted(&ps->a))
		return ;
	if (!assign_index(&ps->a))
		return ;
	while (ps->a.size > 3 && !is_sorted(&ps->a))
	{
		arrange(&maxind, &minind, &ps->a);
		pivot = getpivot(maxind, minind);
		if (pivot > maxind - 3)
			pivot = maxind - 3;
		partition_b(ps, pivot, minind);
	}
	if (!is_sorted(&ps->a))
		sortthree(ps);
	push_backa(ps);
}
