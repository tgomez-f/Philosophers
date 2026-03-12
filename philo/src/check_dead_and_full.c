/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_dead_and_full.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 16:43:56 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/10/13 18:58:05 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	all_ate(t_philo *philo)
{
	int	i;
	int	needed;
	int	eaten;

	if (philo->rules->nbr_of_meals == -1)
		return (0);
	needed = philo->rules->nbr_of_meals;
	i = 0;
	while (i < philo->rules->philo_nbr)
	{
		pthread_mutex_lock(&philo->rules->meals_lock);
		eaten = philo[i].meals_eaten;
		pthread_mutex_unlock(&philo->rules->meals_lock);
		if (eaten < needed)
			return (0);
		i++;
	}
	pthread_mutex_lock(&philo->rules->death_lock);
	philo->rules->philo_died = 1;
	pthread_mutex_unlock(&philo->rules->death_lock);
	return (1);
}

int	check_dead(t_philo *philo, int i)
{
	long	now;
	long	since_last_meal;

	now = gettime();
	pthread_mutex_lock(&philo->rules->meals_lock);
	since_last_meal = now - philo[i].last_meal_eated;
	pthread_mutex_unlock(&philo->rules->meals_lock);
	if (since_last_meal >= philo->rules->time_to_die)
	{
		pthread_mutex_lock(&philo->rules->death_lock);
		philo->rules->philo_died = 1;
		pthread_mutex_unlock(&philo->rules->death_lock);
		pthread_mutex_lock(&philo->rules->print_lock);
		printf("%ld %d died\n", now - philo[i].start_process, philo[i].id);
		pthread_mutex_unlock(&philo->rules->print_lock);
		return (1);
	}
	return (0);
}
