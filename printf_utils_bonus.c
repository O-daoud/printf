/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printf_utils_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 00:00:42 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 21:37:29 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

char	in(const char *big, const char little)
{
	unsigned int	i;

	i = 0;
	if (!big || little == '\0')
		return (0);
	while (big[i])
	{
		if (big[i] == little)
			return (1);
		i++;
	}
	return (0);
}

int	my_atoi(char *nptr, int *index)
{
	int	result;

	result = 0;
	while (nptr[*index] >= '0' && nptr[*index] <= '9')
	{
		result = (result * 10) + (nptr[*index] - '0');
		(*index)++;
	}
	return (result);
}
