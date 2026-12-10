/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pushbacka.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yahia <yahia@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:37:32 by yahia             #+#    #+#             */
/*   Updated: 2026/12/01 07:37:00 by oabu-awa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	findbigest(t_stack *b)
{
	t_node	*curr;
	int		maxind;
	int		maxpos;
	int		i;

	if (!b || !b->head)
		return (0);
	curr = b->head;
	maxind = curr->index;
	maxpos = 0;
	i = 0;
	while (curr)
	{
		if (curr->index > maxind)
		{
			maxind = curr->index;
			maxpos = i;
		}
		curr = curr->next;
		i++;
	}
	return (maxpos);
}

static void	movemaxtop(t_ps *ps, int pos)
{
	int	moves;

	if (pos <= ps->b.size / 2)
	{
		while (pos > 0)
		{
			rb(ps);
			pos--;
		}
	}
	else
	{
		moves = ps->b.size - pos;
		while (moves > 0)
		{
			rrb(ps);
			moves--;
		}
	}
}

void	push_backa(t_ps *ps)
{
	int	pos;

	if (!ps)
		return ;
	while (ps->b.size > 0 && ps->b.head)
	{
		pos = findbigest(&ps->b);
		movemaxtop(ps, pos);
		pa(ps);
	}
}
