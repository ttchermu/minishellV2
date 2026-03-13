/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 16:33:53 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/20 17:46:53 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	print_secure(char ***secure)
{
	int	j;
	int	i;

	j = 0;
	while (secure[j])
	{
		i = 0;
		while (secure[j][i])
		{
			printf("%d - %d\n", j, i);
			printf("%s\n", secure[j][i]);
			i++;
		}
		j++;
	}
}

void	print_decoration(void)
{
	printf("\033[H\033[J");
	printf("\n");
	printf(" __  __    _    _   _  ___    __  __    "
		"_    _   _  ___ \n");
	printf("|  \\/  |  / \\  | \\ | |/ _ \\  |  "
		"\\/  |  / \\  | \\ | |/ _ \\\n");
	printf("| |\\/| | / _ \\ |  \\| | | | | | |\\/| "
		"| / _ \\ |  \\| | | | |\n");
	printf("| |  | |/ ___ \\| |\\  | |_| | | |  | "
		"|/ ___ \\| |\\  | |_| |\n");
	printf("|_|  |_/_/   \\_\\_| \\_|\\___/  |_|  "
		"|_/_/   \\_\\_| \\_|\\___/\n");
	printf("\n");
	printf(" _____ _   _ ____  _   _   _____ _   _ ____  _   _ ____  "
		"_   _ \n");
	printf("|_   _| | | |  _ \\| | | | |_   _| | | |  _ \\| | | |  _ \\"
		"| | | |\n");
	printf("  | | | | | | | | | | | |   | | | | | | | | | | | | | | "
		"| | | |\n");
	printf("  | | | |_| | |_| | |_| |   | | | |_| | |_| | |_| | |_| "
		"| |_| |\n");
	printf("  |_|  \\___/|____/ \\___/    |_|  \\___/|____/ \\___/|____/ "
		"\\___/\n");
	printf("\n");
}

void	free_envp(char **envp, int i)
{
	while (i > 0)
	{
		i--;
		free(envp[i]);
	}
	free(envp);
}

char	**strdup_array(char **envp)
{
	int		i;
	char	**new_envp;

	i = 0;
	while (envp[i])
		i++;
	new_envp = malloc(sizeof(char *) * (i + 1));
	if (!new_envp)
		return (NULL);
	i = 0;
	while (envp[i])
	{
		new_envp[i] = ft_strdup(envp[i]);
		if (!new_envp[i])
		{
			free_envp(new_envp, i);
			return (NULL);
		}
		i++;
	}
	new_envp[i] = NULL;
	return (new_envp);
}

int	ft_arraylen(char **array)
{
	int	i;

	i = 0;
	while (array[i])
		i++;
	return (i);
}
