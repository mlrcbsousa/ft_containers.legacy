#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "map.hpp"
#include <map>

#include "macros.hpp"

typedef std::string	String;

typedef ft::map<String, String>		map_ft;
typedef std::map<String, String>	map_stl;

String	key("key");
String	value("value");

TEST_CASE("Orthodox cannonical") {

	SUBCASE("is default-constructible") {
		CHECK_NOTHROW(map_ft a);
		CHECK_NOTHROW(map_ft());
    }

	SUBCASE("is copy-constructible") {
		map_ft		src_ft;
		map_stl		src_stl;

		map_ft		m_ft(src_ft);
		map_stl		m_stl(src_stl);

		// CHECK(p_ft.first == key);
		// CHECK(p_ft.first == p_stl.first);
		// CHECK(p_ft.second == value);
		// CHECK(p_ft.second == p_stl.second);
    }

	SUBCASE("is copy-assignable") {
		map_ft		src_ft;
		map_stl		src_stl;

		map_ft		m_ft = src_ft;
		map_stl		m_stl = src_stl;

		// CHECK(p_ft.first == key);
		// CHECK(p_ft.first == p_stl.first);
		// CHECK(p_ft.second == value);
		// CHECK(p_ft.second == p_stl.second);
    }

	SUBCASE("is destructible") {
		map_ft*	a = new map_ft();

		CHECK_NOTHROW(delete a);
    }
}
