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

static int	set_mode(t_options *options, t_mode mode)
{
	if (options->mode_set)
		return (-1);
	options->mode = mode;
	options->mode_set = 1;
	return (1);
}

static int	check_flag(const char *arg, t_options *options)
{
	if (!ft_strcmp(arg, "--simple"))
		return (set_mode(options, SIMPLE));
	if (!ft_strcmp(arg, "--medium"))
		return (set_mode(options, MEDIUM));
	if (!ft_strcmp(arg, "--complex"))
		return (set_mode(options, COMPLEX));
	if (!ft_strcmp(arg, "--adaptive"))
		return (set_mode(options, ADAPTIVE));
	if (!ft_strcmp(arg, "--bench"))
	{
		if (options->bench)
			return (-1);
		options->bench = 1;
		return (1);
	}
	return (0);
}

static int	parse_arg_str(const char *arg, t_stack *a)
{
	char	**tokens;
	int		res;

	tokens = ft_split(arg, ' ');
	if (!tokens || !tokens[0])
		return (free_split(tokens), 0);
	res = parse_to_stack(tokens, 0, a);
	free_split(tokens);
	return (res);
}

int	parse_args(int argc, char **argv, t_ps *ps)
{
	int	i;
	int	flag;

	i = 1;
	while (i < argc)
	{
		flag = check_flag(argv[i], &ps->opt);
		if (flag == -1)
			return (0);
		if (flag == 0)
			break ;
		i++;
	}
	if (argc - i <= 0)
		return (0);
	while (i < argc)
	{
		if (!parse_arg_str(argv[i], &ps->a))
			return (0);
		i++;
	}
	return (1);
}
