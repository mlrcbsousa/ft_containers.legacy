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

	SUBCASE("is destructible") {
		pair_ft*	a = new pair_ft();

		CHECK_NOTHROW(delete a);
    }
}

// Stack relational operators

TEST_CASE("Non-member functions - relational operators.") {

	SUBCASE("Supports equality comparisons") {
		pair_ft		ft_1(key, value);
		pair_stl	stl_1(key, value);
		pair_ft		ft_2(key, value);
		pair_stl	stl_2(key, value);

		CHECK(ft_1 == ft_2);
		CHECK(stl_1 == stl_2);
    }

	SUBCASE("Supports inequality comparisons") {
		pair_ft		ft_1(key, value);
		pair_stl	stl_1(key, value);
		pair_ft		ft_2;
		pair_stl	stl_2;

		CHECK(ft_1 != ft_2);
		CHECK(stl_1 != stl_2);
    }

	SUBCASE("Supports inequality comparisons (<, >, <= and >=)") {
		String	key_1("aaa");
		String	value_1("aaa");
		String	key_2("bbb");
		String	value_2("bbb");

		pair_ft		ft_1(key_1, value_1);
		pair_stl	stl_1(key_1, value_1);
		pair_ft		ft_2(key_2, value_2);
		pair_stl	stl_2(key_2, value_2);

		CHECK(ft_1 < ft_2);
		CHECK(stl_1 < stl_2);
		CHECK(ft_1 <= ft_2);
		CHECK(stl_1 <= stl_2);

		ft_1 	= pair_ft(key_2, value_2);
		stl_1 	= pair_stl(key_2, value_2);
		ft_2 	= pair_ft(key_1, value_1);
		stl_2 	= pair_stl(key_1, value_1);

		CHECK(ft_1 > ft_2);
		CHECK(stl_1 > stl_2);
		CHECK(ft_1 >= ft_2);
		CHECK(stl_1 >= stl_2);
	}
}

TEST_CASE("make_pair() - Constructs a pair object with its first element set to \
						 x and its second element set to y.") {
	pair_ft		p_ft = ft::make_pair(key, value);
	pair_stl	p_stl = std::make_pair(key, value);

	CHECK(p_ft.first == key);
	CHECK(p_ft.first == p_stl.first);
	CHECK(p_ft.second == value);
	CHECK(p_ft.second == p_stl.second);
}
