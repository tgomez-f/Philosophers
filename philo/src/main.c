/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 11:35:41 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/10/13 16:47:52 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	cleanup(t_philo *philo)
{
	int	i;
	int	n;

	i = 0;
	n = philo->rules->philo_nbr;
	while (i < n)
	{
		pthread_mutex_destroy(&philo->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&philo->rules->death_lock);
	pthread_mutex_destroy(&philo->rules->meals_lock);
	pthread_mutex_destroy(&philo->rules->print_lock);
	free(philo->forks);
}

void	join_threads(t_philo *philo)
{
	int	i;

	i = 0;
	while (i < philo->rules->philo_nbr)
	{
		pthread_join(philo[i].thread, NULL);
		i++;
	}
}

int	main(int ac, char **av)
{
	t_rules	rules;
	t_philo	*philos;

	if (ac != 5 && ac != 6)
		return (printf("Wrong args\n"), 1);
	if (parsing(av, &rules))
		return (printf("parsing failed\n"), 1);
	philos = init_philo_and_forks(&rules);
	if (!philos)
		return (printf("Initialization failed\n"), 1);
	start_feast(philos);
	if (rules.philo_nbr > 1)
		join_threads(philos);
	cleanup(philos);
	free(philos);
}
