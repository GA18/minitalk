/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: g-alves- <g-alves-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 14:56:00 by g-alves-          #+#    #+#             */
/*   Updated: 2026/02/14 05:23:39 by g-alves-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minitalk.h"

static void		send_bits(t_client *client, char **argv, int mask);
static void		cont_program(int signal);
static t_client	*get_client_pointer(t_client *client);

int	main(int argc, char **argv)
{
	t_client	client;
	int			mask;

	client.bit_count = 0;
	client.bit = 0;
	mask = 1;
	if (argc != 3 || !argv)
		ft_msg_error();
	get_client_pointer(&client);
	signal(SIGUSR1, cont_program);
	send_bits(&client, argv, mask);
}

static void	send_bits(t_client *client, char **argv, int mask)
{
	client->fill_letter = argv[2][client->bit];
	while (argv[2][client->bit])
	{
		while (client->bit_count <= 7)
		{
			client->flag = 1;
			if ((client->fill_letter & mask) == 0)
			{
				kill(ft_atoi(argv[1]), SIGUSR1);
				while (client->flag)
					usleep(10);
			}
			else
			{
				kill(ft_atoi(argv[1]), SIGUSR2);
				while (client->flag)
					usleep(10);
			}
			client->bit_count++;
			mask = mask << 1;
		}
		client->bit_count = 0;
		client->fill_letter = argv[2][++client->bit];
		mask = 1;
	}
}

static void	cont_program(int signal)
{
	t_client	*pointer_client;

	(void)signal;
	pointer_client = get_client_pointer(NULL);
	pointer_client->flag = 0;
}

static t_client	*get_client_pointer(t_client *pointer)
{
	static t_client	*client_pointer;

	if (pointer)
		client_pointer = pointer;
	return (client_pointer);
}
