/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 03:37:08 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/15 08:16:48 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

static int	simulate_one_philo(int time_to_die)
{
	print_one_philo("is thinking", 0);
	print_one_philo("has taken a fork", 0);
	usleep(time_to_die * 1000);
	print_one_philo("died", time_to_die + 1);
	return (0);
}

int	main(int ac, char **av)
{
	int		i;
	int		params[5];
	int		res;
	t_env	env;

	i = 0;
	if (ac < 5 || ac > 6)
		return (display_program_usage());
	ft_memset(params, 0, sizeof(params));
	while (++i < ac)
	{
		if (!ft_ispositivenumber(av[i]))
			return (display_arg_must_be_numbers());
		res = ft_atoi_overflow(av[i], &params[i - 1]);
		if (res || params[i - 1] < 1)
			return (display_arg_must_be_between());
	}
	if (params[0] == 1)
		return (simulate_one_philo(params[1]));
	init_env(&env, params);
	init_philos(&env);
	start_philos(&env);
	free_env(&env);
	return (0);
}
