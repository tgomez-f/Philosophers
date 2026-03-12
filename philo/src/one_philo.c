/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   one_philo.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 14:52:24 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/10/10 09:38:08 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	*diephilo(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	pthread_mutex_lock(&philo->rules->print_lock);
	printf("%ld %d has taken a fork\n", gettime() - philo->start_process,
		philo->id);
	pthread_mutex_unlock(&philo->rules->print_lock);
	ft_usleep(philo->rules->time_to_die, philo);
	pthread_mutex_lock(&philo->rules->print_lock);
	printf("%ld %d died\n", gettime() - philo->start_process, philo->id);
	pthread_mutex_unlock(&philo->rules->print_lock);
	return (NULL);
}

void	one_philo(t_philo *philo)
{
	pthread_create(&philo->thread, NULL, diephilo, philo);
	pthread_join(philo->thread, NULL);
	pthread_mutex_lock(&philo->rules->death_lock);
	philo->rules->philo_died = 1;
	pthread_mutex_unlock(&philo->rules->death_lock);
}
