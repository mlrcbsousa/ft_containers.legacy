/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_tests.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/20 18:02:03 by msousa            #+#    #+#             */
/*   Updated: 2022/11/06 12:44:03 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __MAP_TESTS_H__
# define __MAP_TESTS_H__

# include "macros.hpp"

#if defined(STL) //CREATE A REAL STL EXAMPLE
	# include <map>
	namespace ft = std;
#else
	# include "map.hpp"
#endif

template <typename T>
void	print_map(T& m) {
	LOG("{");
	for (typename T::iterator it = m.begin(); it != m.end(); it++) {
		typename T::iterator	temp = it;

		COUT("  " << it->first << ": " << it->second);
		if (++temp != m.end()) {
			LOG(",");
		} else {
			LOG("");
		}
	}
	LOG("}");
}

template <typename T>
void	print_metrics_map(T& v) {
	LOG("Size: " << v.size());
}

typedef std::string	Map_t;

typedef ft::map<Map_t, Map_t>	Map;
typedef Map::iterator			Map_it;
typedef Map::value_type			Pair;
typedef std::allocator<Pair>	Map_allo;

void	map_tests( void );


#endif /* __MAP_TESTS_H__ */
