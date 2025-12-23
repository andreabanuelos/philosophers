/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 12:43:07 by abanuelo          #+#    #+#             */
/*   Updated: 2025/12/20 20:03:09 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* void	start(t_data *data, t_philo *philos)
{
	pthread_t	supervisor_th;
	int			i;

	i = 0;
	pthread_mutex_init(&data->print_mutex, NULL);
	pthread_mutex_init(&data->finish_mutex, NULL);
	pthread_mutex_init(&data->start_mutex, NULL);
	data->ready = 0;
	data->start_time = get_time_in_ms();
	create_threads(data, philos);
	i = 0;
	while (i < data->nphilo)
	{
		pthread_mutex_lock(&philos[i].meal_mutex);
		philos[i].last_meal = data->start_time;
		pthread_mutex_unlock(&philos[i].meal_mutex);
		i++;
	}
	pthread_create(&supervisor_th, NULL, supervisor_thread, philos);
	data->ready = 1;
	pthread_join(supervisor_th, NULL);
	while_philos(data, philos);
	free_all(data, philos);
} */

void	start(t_data *data, t_philo *philos)
{
	pthread_t	supervisor_th;
	int			i;

	i = 0;
	pthread_mutex_init(&data->print_mutex, NULL);
	pthread_mutex_init(&data->finish_mutex, NULL);
	pthread_mutex_init(&data->start_mutex, NULL);
	set_ready(data, 0);
	data->start_time = get_time_in_ms();
	create_threads(data, philos);
	i = 0;
	while (i < data->nphilo)
	{
		pthread_mutex_lock(&philos[i].meal_mutex);
		philos[i].last_meal = data->start_time;
		pthread_mutex_unlock(&philos[i].meal_mutex);
		i++;
	}
	pthread_create(&supervisor_th, NULL, supervisor_thread, philos);
	set_ready(data, 1);
	pthread_join(supervisor_th, NULL);
	while_philos(data, philos);
	free_all(data, philos);
}

void	create_threads(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < data->nphilo)
	{
		philos[i].id = i + 1;
		pthread_mutex_init(&philos[i].meal_mutex, NULL);
		philos[i].last_meal = data->start_time;
		philos[i].data = data;
		philos[i].left_fork = &data->forks[i];
		if (i == (data->nphilo - 1))
			philos[i].right_fork = philos[0].left_fork;
		else
			philos[i].right_fork = &data->forks[(i + 1)];
		philos[i].has_eaten = 0;
		pthread_create(&philos[i].thread, NULL, routine_thread, &philos[i]);
		i++;
	}
}

void	while_philos(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < data->nphilo)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
}

int	case_one(t_data *data)
{
	printf("0 1 has taken a fork\n");
	usleep(data->ttdie * 1000);
	printf("%lld 1 died\n", data->ttdie);
	return (0);
}
