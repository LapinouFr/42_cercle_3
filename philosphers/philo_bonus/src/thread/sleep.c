/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sleep.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 16:16:50 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 22:28:49 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

static bool	should_die(t_philo *philo, long ts_last_meal)
{
	if (time_micro_now() - ts_last_meal >= *philo->time_die)
	{
		sema_wait(&philo->sem_hungry);
		philo->is_dead = true;
		sema_post(&philo->sem_hungry);
		return (true);
	}
	return (false);
}

bool	super_usleep(t_philo *philo, long time)
{
	long	start;
	long	time_left;
	bool	is_dead;
	long	ts_last_meal;

	start = time_micro_now();
	while (time_micro_now() - start < time)
	{
		usleep(500);
		sema_wait(&philo->sem_hungry);
		is_dead = philo->is_dead;
		ts_last_meal = philo->ts_last_meal;
		sema_post(&philo->sem_hungry);
		if (is_dead)
			return (false);
		if (should_die(philo, ts_last_meal))
			return (false);
		time_left = time - (time_micro_now() - start);
		if (time_left > 0 && time_left < 500)
		{
			usleep(time_left);
			return (true);
		}
	}
	return (true);
}
