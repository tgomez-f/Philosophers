/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_philo_and_forks.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 16:45:35 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/10/13 16:41:45 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	init_mutexs(t_philo *philo)
{
	int	i;

	i = 0;
	philo->forks = malloc(sizeof(pthread_mutex_t) * philo->rules->philo_nbr);
	if (!philo->forks)
		return (printf("Error: malloc failed (forks)\n"), 1);
	while (i < philo->rules->philo_nbr)
	{
		if (pthread_mutex_init(&philo->forks[i], NULL) != 0)
			return (printf("Error: mutex init failed\n"), 1);
		i++;
	}
	pthread_mutex_init(&philo->rules->death_lock, NULL);
	pthread_mutex_init(&philo->rules->meals_lock, NULL);
	pthread_mutex_init(&philo->rules->print_lock, NULL);
	philo->rules->philo_died = 0;
	return (0);
}

void	assign_forks(t_philo *philo)
{
	int	i;

	i = 0;
	while (i < philo->rules->philo_nbr)
	{
		philo[i].left_fork = &philo->forks[(i + 1) % philo->rules->philo_nbr];
		philo[i].right_fork = &philo->forks[i];
		i++;
	}
}

t_philo	*init_philo_and_forks(t_rules *rules)
{
	int		i;
	long	start;
	t_philo	*philo;

	i = 0;
	philo = malloc(sizeof(t_philo) * rules->philo_nbr);
	if (!philo)
		return (printf("Error: malloc failed (philos)\n"), NULL);
	start = gettime();
	while (i < rules->philo_nbr)
	{
		philo[i].id = i + 1;
		philo[i].rules = rules;
		philo[i].meals_eaten = 0;
		philo[i].start_process = start;
		philo[i].last_meal_eated = start;
		i++;
	}
	if (init_mutexs(philo))
	{
		free(philo);
		return (NULL);
	}
	assign_forks(philo);
	return (philo);
}
