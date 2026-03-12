/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_action.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 17:51:26 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/10/10 09:38:15 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	print_action(t_philo *philo, const char *msg)
{
	long	ts;

	pthread_mutex_lock(&philo->rules->death_lock);
	if (philo->rules->philo_died)
	{
		pthread_mutex_unlock(&philo->rules->death_lock);
		return ;
	}
	pthread_mutex_unlock(&philo->rules->death_lock);
	pthread_mutex_lock(&philo->rules->print_lock);
	ts = gettime() - philo->start_process;
	printf("%ld %d %s\n", ts, philo->id, msg);
	pthread_mutex_unlock(&philo->rules->print_lock);
}
