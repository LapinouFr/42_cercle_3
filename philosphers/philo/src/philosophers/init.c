/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 03:54:33 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 22:58:47 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	init_env(t_env *env, int params[5])
{
	env->nb = params[0];
	env->time_die = params[1] * 1000;
	env->time_eat = params[2] * 1000;
	env->time_sleep = params[3] * 1000;
	if (params[4])
		env->max_meals = params[4];
	else
		env->max_meals = -1;
	mtx_init(&env->main_mtx_a);
	mtx_init(&env->main_mtx_b);
	mtx_init(&env->mtx_print);
	env->philo = NULL;
	env->forks = NULL;
	init_forks(env);
}

static void	init_philo(t_env *env, t_philo *philo, int id)
{
	philo->n = &env->nb;
	philo->is_dead = false;
	philo->simu_time_start = &env->simu_time_start;
	philo->time_die = &env->time_die;
	philo->time_eat = &env->time_eat;
	philo->time_sleep = &env->time_sleep;
	philo->max_meals = &env->max_meals;
	philo->ts_last_meal = 0;
	philo->meals_eaten = 0;
	philo->mtx_print = &env->mtx_print;
	if (philo->id % 2 == 0)
	{
		philo->main_lock = &env->main_mtx_a;
		philo->fork_2 = &env->forks[(id + 1) % env->nb];
		philo->fork_1 = &env->forks[id];
	}
	else
	{
		philo->main_lock = &env->main_mtx_b;
		philo->fork_2 = &env->forks[id];
		philo->fork_1 = &env->forks[(id + 1) % env->nb];
	}
	mtx_init(&philo->mtx_hungry);
	mtx_init(&philo->mtx_nb_meals);
}

int	init_philos(t_env *env)
{
	int	i;

	env->philo = malloc(sizeof(t_philo) * env->nb);
	if (!env->philo)
	{
		ft_put_msg(2, "Error: Philosopher allocation failed\n");
		return (1);
	}
	ft_memset(env->philo, 0, sizeof(t_philo) * env->nb);
	i = 0;
	while (i < env->nb)
	{
		env->philo[i].id = i;
		init_philo(env, &env->philo[i], i);
		i++;
	}
	return (0);
}

int	init_forks(t_env *env)
{
	int	i;

	i = -1;
	env->forks = malloc(sizeof(pthread_mutex_t) * env->nb);
	if (!env->forks)
		return (1);
	while (++i < env->nb)
	{
		if (!mtx_init(&env->forks[i]))
		{
			ft_put_msg(2, "Error: Forks mutex init failed\n");
			return (1);
		}
	}
	return (0);
}
