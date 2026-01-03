/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 10:24:10 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 22:27:22 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

bool	return_and_unlock(t_philo *philo, bool one, bool two)
{
	if (two)
	{
		sema_post(philo->sem_forks);
	}
	if (one)
	{
		sema_post(philo->sem_forks);
	}
	return (false);
}

void	got_meal(t_philo *philo, int *phase)
{
	(*phase)++;
	sema_wait(&philo->sem_nb_meals);
	philo->meals_eaten++;
	sema_post(&philo->sem_nb_meals);
	return_and_unlock(philo, true, true);
}

void	set_meal_time(t_philo *philo, long ts)
{
	sema_wait(&philo->sem_hungry);
	philo->ts_last_meal = ts;
	sema_post(&philo->sem_hungry);
}

int	get_nb_meals(t_philo *philo)
{
	int	nb_meals;

	sema_wait(&philo->sem_nb_meals);
	nb_meals = philo->meals_eaten;
	sema_post(&philo->sem_nb_meals);
	return (nb_meals);
}
