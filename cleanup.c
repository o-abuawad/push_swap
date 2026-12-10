/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-awa <oabu-awa@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 08:05:00 by oabu-awa          #+#    #+#             */
/*   Updated: 2026/12/01 08:05:00 by oabu-awa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_stack(t_stack *s)
{
	t_node	*curr;
	t_node	*next;

	if (!s)
		return ;
	curr = s->head;
	while (curr)
	{
		next = curr->next;
		free(curr);
		curr = next;
	}
	s->head = NULL;
	s->size = 0;
}

void	display_error(t_ps *ps)
{
	if (ps)
	{
		free_stack(&ps->a);
		free_stack(&ps->b);
	}
	write(2, "Error\n", 6);
	exit(1);
}
