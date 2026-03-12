/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 16:06:16 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/10/13 16:06:18 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

long	gettime(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

int	isfull(t_philo *philo)
{
	int	meals;

	if (philo->rules->nbr_of_meals == -1)
		return (0);
	pthread_mutex_lock(&philo->rules->meals_lock);
	meals = philo->meals_eaten;
	pthread_mutex_unlock(&philo->rules->meals_lock);
	if (meals >= philo->rules->nbr_of_meals)
		return (1);
	return (0);
}

void	ft_usleep(long ms, t_philo *philo)
{
	long	start;

	start = gettime();
	while (!is_dead(philo) && (gettime() - start < ms))
		usleep(500);
}

int	is_dead(t_philo *philo)
{
	int	dead;

	pthread_mutex_lock(&philo->rules->death_lock);
	dead = philo->rules->philo_died;
	pthread_mutex_unlock(&philo->rules->death_lock);
	return (dead);
}
