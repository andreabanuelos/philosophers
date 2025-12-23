/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 14:32:30 by abanuelo          #+#    #+#             */
/*   Updated: 2025/12/20 20:01:41 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	get_time_in_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	print_state(t_philo *philo, char *msg)
{
	long long	moment_time;

	pthread_mutex_lock(&philo->data->print_mutex);
	if (get_finish(philo->data))
	{
		pthread_mutex_unlock(&philo->data->print_mutex);
		return ;
	}
	moment_time = get_time_in_ms() - philo->data->start_time;
	printf("%lld %d %s\n", moment_time, philo->id, msg);
	pthread_mutex_unlock(&philo->data->print_mutex);
}

int	get_ready(t_data *data)
{
	int	r;

	pthread_mutex_lock(&data->start_mutex);
	r = data->ready;
	pthread_mutex_unlock(&data->start_mutex);
	return (r);
}

void	set_ready(t_data *data, int value)
{
	pthread_mutex_lock(&data->start_mutex);
	data->ready = value;
	pthread_mutex_unlock(&data->start_mutex);
}
