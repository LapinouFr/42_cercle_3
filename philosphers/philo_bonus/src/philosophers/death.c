/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   death.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 16:20:14 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 22:26:03 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

bool	all_meals_eaten(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->nb)
	{
		sema_wait(&env->philo[i].sem_nb_meals);
		if (env->philo[i].meals_eaten < env->max_meals)
		{
			sema_post(&env->philo[i].sem_nb_meals);
			return (false);
		}
		sema_post(&env->philo[i].sem_nb_meals);
		i++;
		usleep(1);
	}
	return (true);
}

static bool	was_dead_philosopher(t_env *env, bool is_dead, int i)
{
	long	ts_death;

	if (is_dead)
	{
		ts_death = time_micro_now();
		sema_wait(&env->sem_print);
		print_status(&env->philo[i], "died", ts_death);
		sema_post(&env->sem_print);
		return (true);
	}
	return (false);
}

static bool	should_die(t_env *env, long ts_last_meal, int i)
{
	long	ts_death;

	if (time_micro_now() - ts_last_meal >= env->time_die)
	{
		sema_wait(&env->philo[i].sem_nb_meals);
		if (env->philo[i].meals_eaten == env->max_meals)
		{
			sema_post(&env->philo[i].sem_nb_meals);
			i++;
			return (false);
		}
		sema_post(&env->philo[i].sem_nb_meals);
		sema_wait(&env->philo[i].sem_hungry);
		env->philo[i].is_dead = true;
		sema_post(&env->philo[i].sem_hungry);
		ts_death = time_micro_now();
		sema_wait(&env->sem_print);
		print_status(&env->philo[i], "died", ts_death);
		sema_post(&env->sem_print);
		return (true);
	}
	return (false);
}

bool	has_dead_philosopher(t_env *env)
{
	int		i;
	bool	is_dead;
	long	ts_last_meal;

	i = 0;
	while (i < env->nb)
	{
		sema_wait(&env->philo[i].sem_hungry);
		is_dead = env->philo[i].is_dead;
		ts_last_meal = env->philo[i].ts_last_meal;
		sema_post(&env->philo[i].sem_hungry);
		if (was_dead_philosopher(env, is_dead, i))
			return (true);
		if (should_die(env, ts_last_meal, i))
			return (true);
		i++;
		usleep(1);
	}
	return (false);
}
