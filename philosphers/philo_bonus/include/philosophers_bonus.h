/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_bonus.h                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 04:14:52 by smaitre           #+#    #+#             */
/*   Updated: 2025/06/19 00:51:11 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_BONUS_H
# define PHILOSOPHERS_BONUS_H

# define _DEFAULT_SOURCE
# define _POSIX_C_SOURCE 200809L

# include <pthread.h>
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>
# include <limits.h>
# include <stdbool.h>
# include <semaphore.h>

# define RD "\x1b[31m"
# define BRD "\x1b[91m"
# define GN "\x1b[32m"
# define BGN "\x1b[92m"
# define YL "\x1b[33m"
# define BYL "\x1b[93m"
# define BL "\x1b[34m"
# define BBL "\x1b[94m"
# define MG "\x1b[35m"
# define BMG "\x1b[95m"
# define CY "\x1b[36m"
# define BCY "\x1b[96m"

# define RT "\x1b[0m"
# define BD "\x1b[1m"
# define RV "\x1b[7m"

typedef sem_t			t_sem;
typedef struct timeval	t_timeval;
typedef struct s_philo	t_philo;
typedef struct s_env	t_env;

typedef struct s_philo
{
	unsigned int	id;
	pthread_t		tid;
	long			*simu_time_start;
	long			*time_die;
	long			*time_eat;
	long			*time_sleep;
	int				*n;
	int				*max_meals;
	int				meals_eaten;
	long			ts_last_meal;
	t_sem			*sem_forks;
	t_sem			*sem_main;
	t_sem			sem_hungry;
	t_sem			sem_nb_meals;
	t_sem			*sem_print;
	bool			is_dead;
}	t_philo;

typedef struct s_time
{
	time_t				tv_sec;
	suseconds_t			tv_usec;
}						t_time;

typedef struct s_env
{
	int					nb;
	long				time_die;
	long				time_eat;
	long				time_sleep;
	int					max_meals;
	long				simu_time_start;
	t_sem				main_sem_a;
	t_sem				main_sem_b;
	t_sem				sem_print;
	t_sem				sem_forks;
	t_philo				*philo;
}	t_env;

/**
 * UTILS
 */

void	ft_put_msg(int fd, const char *msg);
int		ft_isdigit(int c);
int		ft_atoi_overflow(const char *str, int *res);
bool	ft_ispositivenumber(char *str);
void	*ft_memset(void *s, int c, size_t n);
bool	thd_create(pthread_t *tid, void *(*philo_thd)(void *), void *data);
bool	thd_join(pthread_t tid);
long	time_micro_now(void);

/**
 * SEMAPHORE
 */

bool	sema_init(t_sem *sem, unsigned int value);
bool	sema_destroy(t_sem *sem);
bool	sema_wait(t_sem *sem);
bool	sema_post(t_sem *sem);

/**
 * DISPLAY
 */

int		display_program_usage(void);
int		display_arg_must_be_numbers(void);
int		display_arg_must_be_between(void);
bool	check_log(t_philo *philo, char *status, long m_timestamp);
void	print_status(t_philo *philo, char *status, long m_timestamp);
void	print_one_philo(char *status, long m_timestamp);

/**
 * PHILOSOPERS
 */

void	terminator(t_env *env);
int		free_env(t_env *env);
void	init_env(t_env *env, int params[5]);
int		init_philos(t_env *env);
void	start_philos(t_env *env);
void	*philo_run(void *philo);
void	supervisor(t_env *env);
bool	has_dead_philosopher(t_env *env);
bool	all_meals_eaten(t_env *env);

/**
 * HELPERS
 */

bool	return_and_unlock(t_philo *philo, bool one, bool two);
int		get_nb_meals(t_philo *philo);
bool	super_usleep(t_philo *philo, long time);
void	set_meal_time(t_philo *philo, long ts);
void	got_meal(t_philo *philo, int *phase);

#endif
