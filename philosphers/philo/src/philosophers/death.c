/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   death.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 15:55:51 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 22:16:42 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

bool	all_meals_eaten(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->nb)
	{
		mtx_lock(&env->philo[i].mtx_nb_meals);
		if (env->philo[i].meals_eaten < env->max_meals)
		{
			mtx_unlock(&env->philo[i].mtx_nb_meals);
			return (false);
		}
		mtx_unlock(&env->philo[i].mtx_nb_meals);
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
		mtx_lock(&env->mtx_print);
		print_status(&env->philo[i], "died", ts_death);
		mtx_unlock(&env->mtx_print);
		return (true);
	}
	return (false);
}

static bool	should_die(t_env *env, long ts_last_meal, int i)
{
	long	ts_death;

	if (time_micro_now() - ts_last_meal >= env->time_die)
	{
		mtx_lock(&env->philo[i].mtx_nb_meals);
		if (env->philo[i].meals_eaten == env->max_meals)
		{
			mtx_unlock(&env->philo[i].mtx_nb_meals);
			i++;
			return (false);
		}
		mtx_unlock(&env->philo[i].mtx_nb_meals);
		mtx_lock(&env->philo[i].mtx_hungry);
		env->philo[i].is_dead = true;
		mtx_unlock(&env->philo[i].mtx_hungry);
		ts_death = time_micro_now();
		mtx_lock(&env->mtx_print);
		print_status(&env->philo[i], "died", ts_death);
		mtx_unlock(&env->mtx_print);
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
		mtx_lock(&env->philo[i].mtx_hungry);
		is_dead = env->philo[i].is_dead;
		ts_last_meal = env->philo[i].ts_last_meal;
		mtx_unlock(&env->philo[i].mtx_hungry);
		if (was_dead_philosopher(env, is_dead, i))
			return (true);
		if (should_die(env, ts_last_meal, i))
			return (true);
		i++;
		usleep(1);
	}
	return (false);
}
