/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_logger.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/31 07:40:34 by smaitre           #+#    #+#             */
/*   Updated: 2025/05/31 09:52:59 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_LOGGER_H
# define FT_LOGGER_H

# include <stddef.h>
# include <stdbool.h>

# define LOG_BUF_CAP 1024

typedef struct s_logger
{
	char	buf[LOG_BUF_CAP];
	size_t	pos;
}	t_logger;

void	*ft_memset(void *s, int c, size_t n);
void	log_init(t_logger *lg);
void	log_puts(t_logger *lg, const char *s);
void	log_putch(t_logger *lg, char c);
bool	log_putlong(t_logger *lg, long n);
void	log_flush(int fd, t_logger *lg, bool to_file);

#endif