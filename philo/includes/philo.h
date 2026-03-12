/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 11:18:44 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/10/13 16:15:04 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_rules
{
	int				philo_nbr;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				nbr_of_meals;

	int				philo_died;
	pthread_mutex_t	death_lock;
	pthread_mutex_t	meals_lock;
	pthread_mutex_t	print_lock;

}					t_rules;

typedef struct s_philo
{
	int				id;
	long			last_meal_eated;
	long			start_process;
	int				meals_eaten;

	pthread_mutex_t	*right_fork;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*forks;

	pthread_t		thread;
	t_rules			*rules;

}					t_philo;

//===== utils

void				exit_clean(t_philo *philo);

long				gettime(void);

void				ft_usleep(long ms, t_philo *philo);

int					is_dead(t_philo *philo);

void				print_action(t_philo *philo, const char *msg);

//===== parsing et init

int					parsing(char **av, t_rules *rules);

t_philo				*init_philo_and_forks(t_rules *rules);

//===== simulation philo

void				one_philo(t_philo *philo);

int					start_feast(t_philo *philo);

void				eat(t_philo *philo);

void				sleeping(t_philo *philo);

void				think(t_philo *philo);

int					isfull(t_philo *philo);

int					check_dead(t_philo *philo, int i);

int					all_ate(t_philo *philo);

#endif