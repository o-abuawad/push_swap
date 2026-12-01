/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-awa <oabu-awa@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 12:04:03 by oabu-awa          #+#    #+#             */
/*   Updated: 2026/12/01 07:37:00 by oabu-awa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_pos(t_stack *a)
{
	t_node	*curr;
	int		min_val;
	int		min_pos;
	int		pos;

	curr = a->head;
	min_val = curr->val;
	min_pos = 0;
	pos = 0;
	while (curr)
	{
		if (curr->val < min_val)
		{
			min_val = curr->val;
			min_pos = pos;
		}
		curr = curr->next;
		pos++;
	}
	return (min_pos);
}

void	selection_sort(t_ps *ps)
{
	int	pos;
	int	steps;

	if (!ps || ps->a.size < 2 || is_sorted(&ps->a))
		return ;
	while (ps->a.size > 0)
	{
		pos = find_min_pos(&ps->a);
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
	while (ps->b.size > 0)
		pa(ps);
}
