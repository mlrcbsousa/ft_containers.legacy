#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "utility.hpp"
#include <utility>

#include "macros.hpp"

typedef std::string	String;

typedef ft::pair<String, String>	pair_ft;
typedef std::pair<String, String>	pair_stl;

String	key("key");
String	value("value");

TEST_CASE("Orthodox cannonical") {

	SUBCASE("is default-constructible") {
		CHECK_NOTHROW(pair_ft a);
		CHECK_NOTHROW(pair_ft());
    }

	SUBCASE("is constructible with first and second arguments") {
		CHECK_NOTHROW(pair_ft p(key, value));

		pair_ft		p_ft(key, value);
		pair_stl	p_stl(key, value);

		CHECK(p_ft.first == key);
		CHECK(p_ft.first == p_stl.first);
		CHECK(p_ft.second == value);
		CHECK(p_ft.second == p_stl.second);
    }

	SUBCASE("is copy-constructible") {
		pair_ft		src_ft(key, value);
		pair_stl	src_stl(key, value);

		pair_ft		p_ft(src_ft);
		pair_stl	p_stl(src_stl);

		CHECK(p_ft.first == key);
		CHECK(p_ft.first == p_stl.first);
		CHECK(p_ft.second == value);
		CHECK(p_ft.second == p_stl.second);
    }

	SUBCASE("is copy-assignable") {
		pair_ft		src_ft(key, value);
		pair_stl	src_stl(key, value);

		pair_ft		p_ft = src_ft;
		pair_stl	p_stl = src_stl;

		CHECK(p_ft.first == key);
		CHECK(p_ft.first == p_stl.first);
		CHECK(p_ft.second == value);
		CHECK(p_ft.second == p_stl.second);
    }

	// SUBCASE("is destructible") {
	// 	pair_ft*	a = new pair_ft();

	// 	CHECK_NOTHROW(delete a);
    // }
}
