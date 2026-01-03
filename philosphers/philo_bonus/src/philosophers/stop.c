/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 22:07:27 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/19 00:51:19 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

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
		sema_destroy(&env->philo[i].sem_hungry);
		sema_destroy(&env->philo[i].sem_nb_meals);
		i++;
	}
}

int	free_env(t_env *env)
{
	sema_destroy(&env->main_sem_a);
	sema_destroy(&env->main_sem_b);
	sema_destroy(&env->sem_forks);
	sema_destroy(&env->sem_print);
	if (env->philo)
		free(env->philo);
	return (0);
}
