/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 03:54:33 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/19 00:51:13 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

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
	sema_init(&env->main_sem_a, 0);
	sema_init(&env->main_sem_b, 0);
	sema_init(&env->sem_print, 1);
	sema_init(&env->sem_forks, env->nb);
	env->philo = NULL;
}

static void	init_philo(t_env *env, t_philo *philo)
{
	philo->n = &env->nb;
	philo->simu_time_start = &env->simu_time_start;
	philo->time_die = &env->time_die;
	philo->time_eat = &env->time_eat;
	philo->time_sleep = &env->time_sleep;
	philo->max_meals = &env->max_meals;
	philo->ts_last_meal = 0;
	philo->meals_eaten = 0;
	philo->sem_print = &env->sem_print;
	philo->sem_forks = &env->sem_forks;
	if (philo->id % 2 == 0)
	{
		philo->sem_main = &env->main_sem_a;
	}
	else
	{
		philo->sem_main = &env->main_sem_b;
	}
	sema_init(&philo->sem_hungry, 1);
	sema_init(&philo->sem_nb_meals, 1);
}

int	init_philos(t_env *env)
{
	int	i;

	env->philo = malloc(sizeof(t_philo) * env->nb);
	if (!env->philo)
		return (1);
	ft_memset(env->philo, 0, sizeof(t_philo) * env->nb);
	i = 0;
	while (i < env->nb)
	{
		env->philo[i].id = i;
		init_philo(env, &env->philo[i]);
		i++;
	}
	return (0);
}
