/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 16:29:33 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/18 16:52:29 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"
#include "ft_logger.h"

int	display_program_usage(void)
{
	t_logger	logger;

	log_init(&logger);
	log_puts(&logger, "Usage:\n./philo ");
	log_puts(&logger, "<"BYL"P"RT"> ");
	log_puts(&logger, "<"BYL"D"RT"> ");
	log_puts(&logger, "<"BYL"E"RT"> ");
	log_puts(&logger, "<"BYL"S"RT"> ");
	log_puts(&logger, "["BCY"M"RT"]\n\n");
	log_puts(&logger, "  "BYL"P"RT"     : Number of philosophers\n");
	log_puts(&logger, "  "BYL"D"RT"     : Time to die in ms\n");
	log_puts(&logger, "  "BYL"E"RT"     : Time to eat in ms\n");
	log_puts(&logger, "  "BYL"S"RT"     : Time to sleep in ms\n");
	log_puts(&logger, "  "BCY"M"RT"     : Optional Number of meals\n");
	log_puts(&logger, RT);
	log_flush(2, &logger, false);
	return (1);
}

int	display_arg_must_be_numbers(void)
{
	t_logger	logger;

	log_init(&logger);
	log_puts(&logger, BRD);
	log_puts(&logger, "Error : all arguments must be positive numbers\n");
	log_puts(&logger, RT);
	log_flush(2, &logger, false);
	return (1);
}

int	display_arg_must_be_between(void)
{
	t_logger	logger;

	log_init(&logger);
	log_puts(&logger, BRD);
	log_puts(&logger, "Error : argument value > 1 required\n");
	log_puts(&logger, RT);
	log_flush(2, &logger, false);
	return (1);
}
