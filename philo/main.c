/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 18:51:48 by abanuelo          #+#    #+#             */
/*   Updated: 2025/12/20 12:55:35 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_data		data;
	t_philo		*philos;

	data.finish = 0;
	if (argc != 5 && argc != 6)
		return (printf("Error\nInvalid ammount of arguments.\n"), 1);
	if (check_arguments(argc - 1, argv, &data))
		return (1);
	if (data.nphilo == 1)
		return (case_one(&data));
	philos = malloc(sizeof(t_philo) * data.nphilo);
	if (!philos)
		return (printf("Error\nNot possible to create the threads.\n"), 1);
	if (init_forks(&data))
		return (1);
	start(&data, philos);
	return (0);
}
