/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 02:42:06 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 16:09:45 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	creator(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->nb)
	{
		mtx_lock(&env->philo[i].mtx_hungry);
		env->philo[i].ts_last_meal = time_micro_now();
		mtx_unlock(&env->philo[i].mtx_hungry);
		thd_create(&env->philo[i].tid, philo_run, &env->philo[i]);
		i++;
	}
	i = 0;
	env->simu_time_start = time_micro_now();
	while (i < env->nb)
	{
		mtx_lock(&env->philo[i].mtx_hungry);
		env->philo[i].ts_last_meal = env->simu_time_start;
		mtx_unlock(&env->philo[i].mtx_hungry);
		i++;
	}
}

void	start_philos(t_env *env)
{
	mtx_lock(&env->main_mtx_b);
	mtx_lock(&env->main_mtx_a);
	creator(env);
	supervisor(env);
	terminator(env);
}
