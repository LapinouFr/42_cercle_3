/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   semaphore.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 21:47:32 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 16:53:13 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"
#include <errno.h>

bool	sema_init(t_sem *sem, unsigned int value)
{
	if (sem_init(sem, 0, value) != 0)
		return (false);
	return (true);
}

bool	sema_destroy(t_sem *sem)
{
	if (sem_destroy(sem) != 0)
		return (false);
	return (true);
}

bool	sema_wait(t_sem *sem)
{
	while (sem_wait(sem) == -1 && errno == EINTR)
		;
	return (true);
}

bool	sema_post(t_sem *sem)
{
	if (sem_post(sem) != 0)
		return (false);
	return (true);
}
