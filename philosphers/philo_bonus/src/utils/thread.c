/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   forking.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 22:45:57 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/19 00:30:52 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

bool	thd_create(pthread_t *tid, void *(*philo_thd)(void *), void *data)
{
	if (pthread_create(tid, NULL, philo_thd, data) != 0)
		return (false);
	return (true);
}

bool	thd_join(pthread_t tid)
{
	if (pthread_join(tid, NULL) != 0)
		return (false);
	return (true);
}
