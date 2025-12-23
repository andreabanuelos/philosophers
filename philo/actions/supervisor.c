/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   supervisor.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/05 12:13:36 by abanuelo          #+#    #+#             */
/*   Updated: 2025/12/22 13:40:45 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*supervisor_thread(void *arg)
{
	t_philo	*philos;

	philos = (t_philo *)arg;
	supervisor(philos[0].data, philos);
	return (NULL);
}

void	supervisor(t_data *data, t_philo *philos)
{
	int			i;
	long long	diff;

	while (!get_finish(data))
	{
		i = 0;
		while (i < data->nphilo && !get_finish(data))
		{
			pthread_mutex_lock(&philos[i].meal_mutex);
			diff = get_time_in_ms() - philos[i].last_meal;
			pthread_mutex_unlock(&philos[i].meal_mutex);
			if (diff >= data->ttdie)
			{
				philo_died(data, philos, i);
				return ;
			}
			if (data->must_eat != -1)
			{
				if (philos_ate(data, philos))
					return ;
			}
			i++;
		}
		usleep(100);
	}
}

void	philo_died(t_data *data, t_philo *philos, int i)
{
	pthread_mutex_lock(&data->print_mutex);
	if (!get_finish(data))
	{
		set_finish(data, 1);
		printf(
			"%lld %d died\n", get_time_in_ms() - data->start_time,
			philos[i].id);
	}
	pthread_mutex_unlock(&data->print_mutex);
}

int	philos_ate(t_data *data, t_philo *philos)
{
	int	i;
	int	eaten;

	i = 0;
	while (i < data->nphilo)
	{
		pthread_mutex_lock(&philos[i].meal_mutex);
		eaten = philos[i].has_eaten;
		pthread_mutex_unlock(&philos[i].meal_mutex);
		if (eaten < data->must_eat)
			return (0);
		i++;
	}
	set_finish(data, 1);
	return (1);
}
