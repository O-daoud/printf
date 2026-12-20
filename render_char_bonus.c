/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_char_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:00 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 21:37:32 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	print_char(t_data *data, char ch)
{
	if (data->format.width > 1)
	{
		if (data->format.minus)
		{
			putnchar_in_buf(data, 1, ch);
			putnchar_in_buf(data, data->format.width - 1, ' ');
		}
		else
		{
			putnchar_in_buf(data, data->format.width - 1, ' ');
			putnchar_in_buf(data, 1, ch);
		}
	}
	else
		putnchar_in_buf(data, 1, ch);
}
