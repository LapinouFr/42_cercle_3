/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   supervisor.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 10:12:30 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 16:47:36 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	wait_start(t_env *env)
{
	mtx_unlock(&env->main_mtx_a);
	usleep(env->time_eat / 2);
	mtx_unlock(&env->main_mtx_b);
}

static void	set_stop_simulation(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->nb)
	{
		mtx_lock(&env->philo[i].mtx_hungry);
		env->philo[i].is_dead = true;
		mtx_unlock(&env->philo[i].mtx_hungry);
		i++;
	}
}

void	supervisor(t_env *env)
{
	bool	all_eaten;
	bool	dead_philo;

	wait_start(env);
	all_eaten = false;
	dead_philo = false;
	while (!dead_philo && !all_eaten)
	{
		all_eaten = false;
		if (env->max_meals != -1 && all_meals_eaten(env))
			all_eaten = true;
		dead_philo = has_dead_philosopher(env);
		if (dead_philo)
		{
			set_stop_simulation(env);
			return ;
		}
		usleep(1);
	}
}
