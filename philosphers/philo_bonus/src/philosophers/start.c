/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 02:42:06 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/19 00:31:24 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

void	creator(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->nb)
	{
		sema_wait(&env->philo[i].sem_hungry);
		env->philo[i].ts_last_meal = time_micro_now();
		sema_post(&env->philo[i].sem_hungry);
		thd_create(&env->philo[i].tid, philo_run, &env->philo[i]);
		i++;
	}
	i = 0;
	env->simu_time_start = time_micro_now();
	while (i < env->nb)
	{
		sema_wait(&env->philo[i].sem_hungry);
		env->philo[i].ts_last_meal = env->simu_time_start;
		sema_post(&env->philo[i].sem_hungry);
		i++;
	}
}

void	start_philos(t_env *env)
{
	creator(env);
	supervisor(env);
	terminator(env);
}
