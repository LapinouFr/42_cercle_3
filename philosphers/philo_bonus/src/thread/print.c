/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 03:52:40 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 22:28:30 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"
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
	sema_wait(philo->sem_print);
	sema_wait(&philo->sem_hungry);
	if (philo->is_dead)
	{
		sema_post(&philo->sem_hungry);
		sema_post(philo->sem_print);
		return (false);
	}
	if (m_timestamp - philo->ts_last_meal >= *philo->time_die)
	{
		philo->is_dead = true;
		sema_post(&philo->sem_hungry);
		sema_post(philo->sem_print);
		return (false);
	}
	sema_post(&philo->sem_hungry);
	print_status(philo, status, m_timestamp);
	sema_post(philo->sem_print);
	return (true);
}
