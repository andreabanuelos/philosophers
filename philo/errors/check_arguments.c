/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_arguments.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 20:01:51 by abanuelo          #+#    #+#             */
/*   Updated: 2025/12/10 17:25:13 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_arguments(int argc, char **argv, t_data *data)
{
	if (only_digits(argc, argv))
		return (printf("Error\nInvalid character found.\n"), 1);
	if (parse_args(argc, argv, data))
		return (1);
	if (check_numbers(data))
		return (1);
	return (0);
}

int	only_digits(int argc, char **argv)
{
	int	i;
	int	j;

	i = 1;
	while (i <= argc)
	{
		j = 0;
		while ((argv[i][j] >= 9 && argv[i][j] <= 13) || (argv[i][j] == ' '))
			j++;
		while (argv[i][j])
		{
			if (argv[i][j] < '0' || argv[i][j] > '9')
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int	parse_args(int argc, char **argv, t_data *data)
{
	data->nphilo = long_atoi(argv[1]);
	if (check_size(data->nphilo))
		return (printf("Error\nNumber of philosophers too big.\n"), 1);
	data->ttdie = long_atoi(argv[2]);
	if (check_size(data->ttdie))
		return (printf("Error\nTime to die too big.\n"), 1);
	data->tteat = long_atoi(argv[3]);
	if (check_size(data->tteat))
		return (printf("Error\nTime to eat too big.\n"), 1);
	data->ttsleep = long_atoi(argv[4]);
	if (check_size(data->ttsleep))
		return (printf("Error\nTime to sleep too big.\n"), 1);
	if (argc == 5)
	{
		data->must_eat = long_atoi(argv[5]);
		if (check_size(data->must_eat))
			return (printf("Error\nTimes they must eat is too big.\n"), 1);
	}
	else
		data->must_eat = -1;
	return (0);
}

int	check_numbers(t_data *data)
{
	if (data->nphilo == 0)
		return (printf("Error\nNumber of philosophers must be > 0.\n"), 1);
	if (data->ttdie == 0)
		return (printf("Error\nTime to die must be > 0.\n"), 1);
	if (data->tteat == 0)
		return (printf("Error\nTime to eat must be > 0.\n"), 1);
	if (data->ttsleep == 0)
		return (printf("Error\nTime to sleep must be > 0.\n"), 1);
	if (data->must_eat == 0)
	{
		printf("Error\nNumber of times each philosopher must eat ");
		return (printf("must be > 0.\n"), 1);
	}
	return (0);
}
