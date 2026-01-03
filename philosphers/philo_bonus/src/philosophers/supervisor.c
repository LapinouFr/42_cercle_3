/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   supervisor.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 10:12:30 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 22:07:07 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

static void	wait_start(t_env *env)
{
	int		i;

	i = -1;
	while (++i < env->nb)
		sema_post(&env->main_sem_a);
	usleep(env->time_eat / 2);
	i = -1;
	while (++i < env->nb)
		sema_post(&env->main_sem_b);
}

static void	set_stop_simulation(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->nb)
	{
		sema_wait(&env->philo[i].sem_hungry);
		env->philo[i].is_dead = true;
		sema_post(&env->philo[i].sem_hungry);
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
