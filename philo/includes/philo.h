/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 19:43:17 by abanuelo          #+#    #+#             */
/*   Updated: 2025/12/20 20:02:31 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/time.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_data
{
	long long		nphilo;
	long long		ttdie;
	long long		tteat;
	long long		ttsleep;
	long long		must_eat;
	int				finish;
	int				ready;
	long long		start_time;
	pthread_mutex_t	start_mutex;
	pthread_mutex_t	finish_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	*forks;
}	t_data;

typedef struct s_philo
{
	pthread_t		thread;
	int				id;
	int				has_eaten;
	long long		last_meal;
	t_data			*data;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	meal_mutex;
}	t_philo;

/* ------------errors------------ */
int			check_arguments(int argc, char **argv, t_data *data);
int			only_digits(int argc, char **argv);
int			check_numbers(t_data *data);
int			parse_args(int argc, char **argv, t_data *data);
long long	long_atoi(const char *str);
int			check_size(long long number);

/* ------------start------------ */
void		create_threads(t_data *data, t_philo *philos);
int			init_forks(t_data *data);
void		while_philos(t_data *data, t_philo *philos);
void		start(t_data *data, t_philo *philos);
int			case_one(t_data *data);
int			get_ready(t_data *data);
void		set_ready(t_data *data, int value);

/* ------------supervisor------------ */
void		*supervisor_thread(void *arg);
void		supervisor(t_data *data, t_philo *philos);
void		philo_died(t_data *data, t_philo *philos, int i);
int			philos_ate(t_data *data, t_philo *philos);

/* ------------actions------------ */
long long	get_time_in_ms(void);
void		print_state(t_philo *philo, char *msg);
void		unlock_forks(t_philo *philo, int i);
int			decide_forks(t_philo *philo);
void		smart_sleep(long long time, t_data *data);
void		set_finish(t_data *data, int i);
int			get_finish(t_data *data);

/* ------------routine------------ */
void		*routine_thread(void *arg);
void		routine(t_philo *philo);
int			take_forks_odd(t_philo *philo);
int			take_forks_even(t_philo *philo);
int			eat(t_philo *philo);
void		sleep_philo(t_philo *philo);

/* ------------free------------ */
void		free_all(t_data *data, t_philo *philos);

#endif