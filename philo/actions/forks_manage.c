/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   forks_manage.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 12:42:20 by abanuelo          #+#    #+#             */
/*   Updated: 2025/12/20 20:29:59 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_forks(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->nphilo);
	if (!data->forks)
		return (printf("Error\nNot possible to initialize the forks\n"), 1);
	i = 0;
	while (i < data->nphilo)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			free (data->forks);
			return (printf("Error\nNot possible to initialize the forks\n"), 1);
		}
		i++;
	}
	return (0);
}

int	decide_forks(t_philo *philo)
{
	if (philo->id % 2 != 0)
		return (take_forks_odd(philo));
	else
		return (take_forks_even(philo));
}

int	take_forks_odd(t_philo *philo)
{
	if (get_finish(philo->data))
		return (1);
	pthread_mutex_lock(philo->left_fork);
	if (get_finish(philo->data))
	{
		pthread_mutex_unlock(philo->left_fork);
		return (1);
	}
	print_state(philo, "has taken a fork");
	pthread_mutex_lock(philo->right_fork);
	if (get_finish(philo->data))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return (1);
	}
	print_state(philo, "has taken a fork");
	return (0);
}

int	take_forks_even(t_philo *philo)
{
	if (get_finish(philo->data))
		return (1);
	pthread_mutex_lock(philo->right_fork);
	if (get_finish(philo->data))
	{
		pthread_mutex_unlock(philo->right_fork);
		return (1);
	}
	print_state(philo, "has taken a fork");
	pthread_mutex_lock(philo->left_fork);
	if (get_finish(philo->data))
	{
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
		return (1);
	}
	print_state(philo, "has taken a fork");
	return (2);
}

void	unlock_forks(t_philo *philo, int i)
{
	if (i == 0)
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
	}
	else
	{
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
	}
}
