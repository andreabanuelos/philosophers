/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/05 12:22:13 by abanuelo          #+#    #+#             */
/*   Updated: 2025/12/20 20:39:27 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* void	*routine_thread(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (!philo->data->ready)
		usleep(100);
	if (philo->id % 2 == 0)
		usleep(1000);
	routine(philo);
	return (NULL);
} */

void	*routine_thread(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (!get_ready(philo->data))
		usleep(100);
	if (philo->id % 2 == 0)
		usleep(1000);
	routine(philo);
	return (NULL);
}

void	routine(t_philo *philo)
{
	int	i;

	while (1)
	{
		if (get_finish(philo->data))
			break ;
		i = decide_forks(philo);
		if (get_finish(philo->data) && (i == 0 || i == 2))
		{
			unlock_forks(philo, i);
			break ;
		}
		else if (get_finish(philo->data))
			break ;
		if (eat(philo))
			break ;
		sleep_philo(philo);
		if (get_finish(philo->data))
			break ;
		print_state(philo, "is thinking");
		usleep(500);
	}
}

int	eat(t_philo *philo)
{
	if (!get_finish(philo->data))
	{
		print_state(philo, "is eating");
		smart_sleep(philo->data->tteat, philo->data);
		pthread_mutex_lock(&philo->meal_mutex);
		philo->last_meal = get_time_in_ms();
		philo->has_eaten++;
		pthread_mutex_unlock(&philo->meal_mutex);
		if (philo->has_eaten == philo->data->must_eat)
		{
			unlock_forks(philo, (philo->id % 2));
			return (1);
		}
	}
	if (philo->id % 2 != 0)
	{
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
	}
	else
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
	}
	return (0);
}

void	sleep_philo(t_philo *philo)
{
	if (get_finish(philo->data))
		return ;
	print_state(philo, "is sleeping");
	smart_sleep(philo->data->ttsleep, philo->data);
}
