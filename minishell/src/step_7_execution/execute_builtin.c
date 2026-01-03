/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_builtin.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 04:06:41 by smaitre           #+#    #+#             */
/*   Updated: 2025/05/23 03:08:24 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "module_builtin.h"
#include "module_minishell.h"
#include "texts.h"
#include "ft_std.h"
#include <stdio.h>

static t_builtin_entry	*get_builtin_functions(void)
{
	static t_builtin_entry	builtins[] = {
	{".", builtin_dot},
	{"cd", builtin_cd},
	{"pwd", builtin_pwd},
	{"env", builtin_env},
	{"echo", builtin_echo},
	{"exit", builtin_exit},
	{"export", builtin_export},
	{"unset", builtin_unset},
	{NULL, NULL}
	};

	return (builtins);
}

bool	is_builtin(char *cmd)
{
	t_builtin_entry	*builtins;
	int				i;

	builtins = get_builtin_functions();
	i = 0;
	while (builtins[i].fn != NULL)
	{
		if (ft_strcmp(cmd, builtins[i].name) == 0)
		{
			return (true);
		}
		i++;
	}
	return (false);
}

int	execute_builtin(int argc, char **argv)
{
	t_builtin_entry	*builtins;
	int				i;
	t_mns			*mns;

	builtins = get_builtin_functions();
	i = 0;
	while (builtins[i].fn != NULL)
	{
		if (ft_strcmp(argv[0], builtins[i].name) == 0)
		{
			mns = get_mns(NULL);
			return (builtins[i].fn(mns, argc, argv, NULL));
		}
		i++;
	}
	return (1);
}
