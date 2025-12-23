/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 11:46:37 by abanuelo          #+#    #+#             */
/*   Updated: 2025/12/20 20:09:11 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	long_atoi(const char *str)
{
	long long	result;
	int			i;

	i = 0;
	result = 0;
	while ((str[i] >= 9 && str[i] <= 13) || (str[i] == ' '))
		i++;
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - 48);
		i++;
	}
	return (result);
}

int	check_size(long long number)
{
	if (number < -2147483648 || number > 2147483647)
		return (1);
	return (0);
}

void	smart_sleep(long long time, t_data *data)
{
	long long	start;

	start = get_time_in_ms();
	while (!get_finish(data))
	{
		if (get_time_in_ms() - start >= time)
			break ;
		usleep(50);
	}
}

int	get_finish(t_data *data)
{
	int	i;

	pthread_mutex_lock(&data->finish_mutex);
	i = data->finish;
	pthread_mutex_unlock(&data->finish_mutex);
	return (i);
}

void	set_finish(t_data *data, int i)
{
	pthread_mutex_lock(&data->finish_mutex);
	data->finish = i;
	pthread_mutex_unlock(&data->finish_mutex);
}
