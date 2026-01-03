/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 22:07:27 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 23:11:18 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	terminator(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->nb)
	{
		thd_join(env->philo[i].tid);
		i++;
	}
	i = 0;
	while (i < env->nb)
	{
		mtx_destroy(&env->forks[i]);
		mtx_destroy(&env->philo[i].mtx_hungry);
		mtx_destroy(&env->philo[i].mtx_nb_meals);
		i++;
	}
}

int	free_env(t_env *env)
{
	mtx_destroy(&env->main_mtx_a);
	mtx_destroy(&env->main_mtx_b);
	mtx_destroy(&env->mtx_print);
	if (env->philo)
		free(env->philo);
	if (env->forks)
		free(env->forks);
	return (0);
}
