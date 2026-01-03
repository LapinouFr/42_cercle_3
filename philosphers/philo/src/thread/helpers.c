/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 10:24:10 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 22:17:37 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

bool	return_and_unlock(t_philo *philo, bool one, bool two)
{
	if (two)
	{
		mtx_unlock(philo->fork_2);
	}
	if (one)
	{
		mtx_unlock(philo->fork_1);
	}
	return (false);
}

void	got_meal(t_philo *philo, int *phase)
{
	(*phase)++;
	mtx_lock(&philo->mtx_nb_meals);
	philo->meals_eaten++;
	mtx_unlock(&philo->mtx_nb_meals);
	mtx_unlock(philo->fork_2);
	mtx_unlock(philo->fork_1);
}

void	set_meal_time(t_philo *philo, long ts)
{
	mtx_lock(&philo->mtx_hungry);
	philo->ts_last_meal = ts;
	mtx_unlock(&philo->mtx_hungry);
}

int	get_nb_meals(t_philo *philo)
{
	int	nb_meals;

	mtx_lock(&philo->mtx_nb_meals);
	nb_meals = philo->meals_eaten;
	mtx_unlock(&philo->mtx_nb_meals);
	return (nb_meals);
}
