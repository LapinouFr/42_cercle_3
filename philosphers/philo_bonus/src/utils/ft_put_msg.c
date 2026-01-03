/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_put_msg.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/31 08:17:32 by smaitre           #+#    #+#             */
/*   Updated: 2025/05/31 08:17:56 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_logger.h"

void	ft_put_msg(int fd, const char *msg)
{
	t_logger	logger;

	log_init(&logger);
	log_puts(&logger, msg);
	log_flush(fd, &logger, false);
}
