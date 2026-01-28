/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strchr.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 16:32:30 by talkhati          #+#    #+#             */
/*   Updated: 2025/08/13 16:54:56 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	while (*s != '\0' && *s != (unsigned char)c)
		s++;
	if (*s == (unsigned char)c)
	{
		return ((char *)s);
	}
	return (NULL);
}
/*#include <stdio.h>
#include <string.h>

int	main(void) {

      printf("%s\n", ft_strchr("tala", 'a'));
printf("%s\n", strchr("tala", 'a'));
    return (0);
}*/
