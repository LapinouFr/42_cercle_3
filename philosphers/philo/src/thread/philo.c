/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 16:34:35 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 16:05:33 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static bool	prepare_philo(void *philo, t_philo *ph, int *phase)
{
	if (!philo)
	{
		ft_put_msg(2, "Error: No philosopher\n");
		return (false);
	}
	mtx_lock(ph->main_lock);
	mtx_unlock(ph->main_lock);
	*phase = 0;
	if (ph->id % 2 == 1)
		(*phase)++;
	return (true);
}

static bool	sync_philo(t_philo *ph, int *phase)
{
	long	sleep;
	long	eat;

	sleep = *ph->time_sleep;
	eat = *ph->time_eat;
	if (*ph->time_eat < *ph->time_die)
	{
		if (sleep <= eat && *ph->n % 2 && *phase % *ph->n == (int)ph->id)
		{
			if (!super_usleep(ph, eat))
				return (false);
			(*phase)++;
		}
	}
	return (true);
}

bool	philo_core(t_philo *ph, int *phase)
{
	if (!check_log(ph, "is thinking", time_micro_now()))
		return (return_and_unlock(ph, false, false));
	if (!sync_philo(ph, phase))
		return (return_and_unlock(ph, false, false));
	mtx_lock(ph->fork_1);
	if (!check_log(ph, "has taken a fork", time_micro_now()))
		return (return_and_unlock(ph, true, false));
	mtx_lock(ph->fork_2);
	if (!check_log(ph, "has taken a fork", time_micro_now()))
		return (return_and_unlock(ph, true, true));
	set_meal_time(ph, time_micro_now());
	if (!check_log(ph, "is eating", time_micro_now()))
		return (return_and_unlock(ph, true, true));
	if (!super_usleep(ph, *ph->time_eat))
		return (return_and_unlock(ph, true, true));
	got_meal(ph, phase);
	if (!check_log(ph, "is sleeping", time_micro_now()))
		return (return_and_unlock(ph, false, false));
	if (!super_usleep(ph, *ph->time_sleep))
		return (return_and_unlock(ph, false, false));
	(*phase)++;
	return (true);
}

void	*philo_run(void *philo)
{
	t_philo	*ph;
	int		phase;

	ph = (t_philo *)philo;
	if (!prepare_philo(philo, ph, &phase))
		return (NULL);
	while (get_nb_meals(ph) < *ph->max_meals || *ph->max_meals == -1)
	{
		if (!philo_core(ph, &phase))
			return (NULL);
	}
	return_and_unlock(ph, false, false);
	return (NULL);
}
