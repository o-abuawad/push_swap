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

static int	find_min_idx_pos(t_stack *a)
{
	t_node	*curr;
	int		min_idx;
	int		min_pos;
	int		pos;

	curr = a->head;
	min_idx = curr->index;
	min_pos = 0;
	pos = 0;
	while (curr)
	{
		if (curr->index < min_idx)
		{
			min_idx = curr->index;
			min_pos = pos;
		}
		curr = curr->next;
		pos++;
	}
	return (min_pos);
}

static void	push_min_to_b(t_ps *ps)
{
	int	pos;
	int	steps;

	pos = find_min_idx_pos(&ps->a);
	if (pos <= ps->a.size / 2)
	{
		while (pos-- > 0)
			ra(ps);
	}
	else
	{
		steps = ps->a.size - pos;
		while (steps-- > 0)
			rra(ps);
	}
	pb(ps);
}

static void	sort_small(t_ps *ps)
{
	if (!ps || ps->a.size < 2 || is_sorted(&ps->a))
		return ;
	if (!assign_index(&ps->a))
		return ;
	while (ps->a.size > 3 && !is_sorted(&ps->a))
		push_min_to_b(ps);
	if (!is_sorted(&ps->a))
		sortthree(ps);
	while (ps->b.size > 0)
		pa(ps);
}

void	adaptive_sort(t_ps *ps)
{
	double	disorder;

	if (!ps)
		return ;
	disorder = compute_disorder(&ps->a);
	ps->bench.disorder = disorder;
	if (disorder < 0.2)
		ps->bench.strategy = "Adaptive / O(n^2)";
	else if (disorder < 0.5)
		ps->bench.strategy = "Adaptive / O(n*sqrt(n))";
	else
		ps->bench.strategy = "Adaptive / O(n log n)";
	if (ps->a.size <= 5)
		sort_small(ps);
	else if (disorder < 0.2)
		selection_sort(ps);
	else if (disorder < 0.5)
		medium_sort(ps);
	else
		complex_sort(ps);
}
