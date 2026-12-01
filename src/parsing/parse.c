/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-awa <oabu-awa@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 12:27:47 by oabu-awa          #+#    #+#             */
/*   Updated: 2026/12/01 07:38:00 by oabu-awa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	check_flag(const char *arg, t_options *options)
{
	if (!ft_strcmp(arg, "--simple"))
		options->mode = SIMPLE;
	else if (!ft_strcmp(arg, "--medium"))
		options->mode = MEDIUM;
	else if (!ft_strcmp(arg, "--complex"))
		options->mode = COMPLEX;
	else if (!ft_strcmp(arg, "--adaptive"))
		options->mode = ADAPTIVE;
	else if (!ft_strcmp(arg, "--bench"))
		options->bench = 1;
	else
		return (0);
	return (1);
}

int	parse_args(int argc, char **argv, t_ps *ps)
{
	int		i;
	int		num_args;
	char	**tokens;
	int		res;

	i = 1;
	while (i < argc && check_flag(argv[i], &ps->opt))
		i++;
	num_args = argc - i;
	if (num_args <= 0)
		return (0);
	if (num_args == 1)
	{
		tokens = ft_split(argv[i], ' ');
		if (!tokens || !tokens[0])
			return (free_split(tokens), 0);
		res = parse_to_stack(tokens, 0, &ps->a);
		free_split(tokens);
		return (res);
	}
	return (parse_to_stack(argv, i, &ps->a));
}
