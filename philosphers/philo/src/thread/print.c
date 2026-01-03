/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 03:52:40 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 03:35:54 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include "ft_logger.h"

void	print_one_philo(char *status, long m_timestamp)
{
	t_logger	logger;

	log_init(&logger);
	log_putlong(&logger, m_timestamp);
	log_puts(&logger, " 1 ");
	log_puts(&logger, status);
	log_putch(&logger, '\n');
	log_flush(STDOUT_FILENO, &logger, false);
}

void	print_status(t_philo *philo, char *status, long m_timestamp)
{
	t_logger	logger;

	log_init(&logger);
	log_putlong(&logger, (m_timestamp - *philo->simu_time_start) / 1000);
	log_puts(&logger, " ");
	log_putlong(&logger, philo->id + 1);
	log_putch(&logger, ' ');
	log_puts(&logger, status);
	log_putch(&logger, '\n');
	log_flush(STDOUT_FILENO, &logger, false);
}

bool	check_log(t_philo *philo, char *status, long m_timestamp)
{
	mtx_lock(philo->mtx_print);
	mtx_lock(&philo->mtx_hungry);
	if (philo->is_dead)
	{
		mtx_unlock(&philo->mtx_hungry);
		mtx_unlock(philo->mtx_print);
		return (false);
	}
	if (m_timestamp - philo->ts_last_meal >= *philo->time_die)
	{
		philo->is_dead = true;
		mtx_unlock(&philo->mtx_hungry);
		mtx_unlock(philo->mtx_print);
		return (false);
	}
	mtx_unlock(&philo->mtx_hungry);
	print_status(philo, status, m_timestamp);
	mtx_unlock(philo->mtx_print);
	return (true);
}
