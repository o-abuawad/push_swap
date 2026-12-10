/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-awa <oabu-awa@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 07:46:23 by oabu-awa          #+#    #+#             */
/*   Updated: 2026/12/01 07:38:00 by oabu-awa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_stack *a)
{
	t_node	*curr;

	if (!a || a->size <= 1 || !a->head)
		return (1);
	curr = a->head;
	while (curr->next)
	{
		if (curr->val > curr->next->val)
			return (0);
		curr = curr->next;
	}
	return (1);
}

double	compute_disorder(t_stack *a)
{
	t_node	*i_node;
	t_node	*j_node;
	long	mistakes;
	long	total_pairs;

	if (!a || a->size <= 1 || !a->head)
		return (0.0);
	mistakes = 0;
	total_pairs = 0;
	i_node = a->head;
	while (i_node)
	{
		j_node = i_node->next;
		while (j_node)
		{
			total_pairs++;
			if (i_node->val > j_node->val)
				mistakes++;
			j_node = j_node->next;
		}
		i_node = i_node->next;
	}
	if (total_pairs == 0)
		return (0.0);
	return ((double)mistakes / (double)total_pairs);
}
