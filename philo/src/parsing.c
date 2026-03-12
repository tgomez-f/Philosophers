/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 11:38:29 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/10/13 17:19:43 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

static int	is_space(char c)
{
	return ((c >= 9 && c <= 13) || c == 32);
}

long	ft_atol(const char *str)
{
	long	num;
	int		i;

	if (!str || !str[0])
		return (-1);
	i = 0;
	while (is_space(str[i]))
		i++;
	if (str[i] == '+')
		i++;
	else if (str[i] == '-')
		return (-1);
	if (!is_digit(str[i]))
		return (-1);
	num = 0;
	while (is_digit(str[i]))
	{
		num = num * 10 + (str[i] - '0');
		if (num > INT_MAX)
			return (-1);
		i++;
	}
	if (str[i] != '\0')
		return (-1);
	return (num);
}

int	parsing(char **av, t_rules *rules)
{
	rules->philo_nbr = ft_atol(av[1]);
	if (rules->philo_nbr == -1 || rules->philo_nbr == 0
		|| rules->philo_nbr > 200)
		return (1);
	rules->time_to_die = ft_atol(av[2]);
	if (rules->time_to_die == -1 || rules->time_to_die == 0)
		return (1);
	rules->time_to_eat = ft_atol(av[3]);
	if (rules->time_to_eat == -1 || rules->time_to_eat == 0)
		return (1);
	rules->time_to_sleep = ft_atol(av[4]);
	if (rules->time_to_sleep == -1 || rules->time_to_sleep == 0)
		return (1);
	if (av[5])
	{
		rules->nbr_of_meals = ft_atol(av[5]);
		if (rules->nbr_of_meals == -1)
			return (1);
		if (rules->nbr_of_meals == 0)
			return (2);
	}
	else
		rules->nbr_of_meals = -1;
	return (0);
}
