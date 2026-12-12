/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assign_index.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-awa <oabu-awa@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 12:32:53 by oabu-awa          #+#    #+#             */
/*   Updated: 2026/12/12 12:32:56 by oabu-awa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_arr(int *arr, int size)
{
	int	i;
	int	j;
	int	tmp;

	i = 0;
	while (i < size - 1)
	{
		j = 0;
		while (j < size - i - 1)
		{
			if (arr[j] > arr[j + 1])
			{
				tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

static void	map_ind(t_node *curr, int *arr, int size)
{
	int	i;

	while (curr)
	{
		i = 0;
		while (i < size)
		{
			if (curr->val == arr[i])
			{
				curr->index = i;
				break ;
			}
			i++;
		}
		curr = curr->next;
	}
}

int	assign_index(t_stack *a)
{
	int		*arr;
	t_node	*curr;
	int		i;

	if (!a || !a->head || a->size <= 0)
		return (0);
	arr = malloc(sizeof(int) * a->size);
	if (!arr)
		return (0);
	curr = a->head;
	i = 0;
	while (curr)
	{
		arr[i++] = curr->val;
		curr = curr->next;
	}
	sort_arr(arr, a->size);
	map_ind(a->head, arr, a->size);
	free(arr);
	return (1);
}
