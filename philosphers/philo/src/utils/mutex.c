/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mutex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 21:47:32 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/05 23:00:43 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

bool	mtx_init(pthread_mutex_t *mutex)
{
	if (pthread_mutex_init(mutex, NULL))
		return (false);
	return (true);
}

bool	mtx_destroy(pthread_mutex_t *mutex)
{
	if (pthread_mutex_destroy(mutex))
		return (false);
	return (true);
}

bool	mtx_lock(pthread_mutex_t *mutex)
{
	if (pthread_mutex_lock(mutex))
		return (false);
	return (true);
}

bool	mtx_unlock(pthread_mutex_t *mutex)
{
	if (pthread_mutex_unlock(mutex))
		return (false);
	return (true);
}
