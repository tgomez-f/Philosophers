/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 17:27:04 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/10/10 09:37:15 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	sleeping(t_philo *philo)
{
	if (is_dead(philo))
		return ;
	print_action(philo, "is sleeping");
	ft_usleep(philo->rules->time_to_sleep, philo);
}

void	think(t_philo *philo)
{
	if (is_dead(philo))
		return ;
	print_action(philo, "is thinking");
	ft_usleep((philo->rules->time_to_die - (philo->rules->time_to_eat
				+ philo->rules->time_to_sleep)) * 0.8, philo);
}

void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(philo->left_fork);
		print_action(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(philo->right_fork);
		print_action(philo, "has taken a fork");
	}
}

void	drop_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

void	eat(t_philo *philo)
{
	if (is_dead(philo))
		return ;
	take_forks(philo);
	if (is_dead(philo))
	{
		drop_forks(philo);
		return ;
	}
	print_action(philo, "is eating");
	pthread_mutex_lock(&philo->rules->meals_lock);
	philo->last_meal_eated = gettime();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->rules->meals_lock);
	ft_usleep(philo->rules->time_to_eat, philo);
	drop_forks(philo);
}
