/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_feast.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 18:52:49 by tgomez-f          #+#    #+#             */
/*   Updated: 2026/02/24 15:22:05 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	*simulation(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	if (philo->id % 2 == 0)
		ft_usleep(5, philo);
	while (!is_dead(philo) && !isfull(philo))
	{
		if (is_dead(philo))
			break ;
		eat(philo);
		if (is_dead(philo))
			break ;
		sleeping(philo);
		if (is_dead(philo))
			break ;
		think(philo);
	}
	return (NULL);
}

void	monitor(t_philo *philo)
{
	int	i;

	while (1)
	{
		i = 0;
		while (i < philo->rules->philo_nbr)
		{
			if (check_dead(philo, i))
				return ;
			if (all_ate(philo))
				return ;
			pthread_mutex_lock(&philo->rules->death_lock);
			if (philo->rules->philo_died)
			{
				pthread_mutex_unlock(&philo->rules->death_lock);
				return ;
			}
			pthread_mutex_unlock(&philo->rules->death_lock);
			i++;
		}
		usleep(300);
	}
}

int	start_feast(t_philo *philo)
{
	int	i;

	i = 0;
	if (philo->rules->nbr_of_meals == 0)
		return (0);
	if (philo->rules->philo_nbr == 1)
	{
		one_philo(philo);
		return (0);
	}
	while (i < philo->rules->philo_nbr)
	{
		pthread_create(&philo[i].thread, NULL, simulation, &philo[i]);
		i++;
	}
	monitor(philo);
	return (0);
}
