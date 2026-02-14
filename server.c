/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: g-alves- <g-alves-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 14:55:55 by g-alves-          #+#    #+#             */
/*   Updated: 2026/02/14 05:16:54 by g-alves-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	ft_handler_server(int signum, siginfo_t *info, void *context);

int	main(void)
{
	struct sigaction	signal_config;

	sigemptyset(&signal_config.sa_mask);
	signal_config.sa_flags = SA_SIGINFO;
	signal_config.sa_sigaction = ft_handler_server;
	sigaction(SIGUSR1, &signal_config, NULL);
	sigaction(SIGUSR2, &signal_config, NULL);
	ft_printf("O PID do Servidor é: %i\n", getpid());
	while (1)
		pause();
}

static void	ft_handler_server(int signum, siginfo_t *info, void *context)
{
	static t_client	client;

	(void)context;
	if (signum == SIGUSR1)
		client.bit = 0;
	if (signum == SIGUSR2)
		client.bit = 1;
	client.fill_letter = (client.fill_letter >> 1) | (client.bit << 7);
	client.bit_count++;
	if (client.bit_count == 8)
	{
		write(1, &client.fill_letter, 1);
		client.fill_letter = 0;
		client.bit_count = 0;
	}
	kill(info->si_pid, SIGUSR1);
}
