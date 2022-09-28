#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "type_traits.hpp"

class A {};

TEST_CASE("Trait class that identifies whether T is an integral type.") {

	bool x = ft::is_integral<A>::value;
	CHECK(x == false);

	x = ft::is_integral<float>::value;
	CHECK(x == false);

	x = ft::is_integral<double>::value;
	CHECK(x == false);

	x = ft::is_integral<bool>::value;
	CHECK(x == true);

	x = ft::is_integral<unsigned char>::value;
	CHECK(x == true);

	x = ft::is_integral<unsigned short>::value;
	CHECK(x == true);

	x = ft::is_integral<unsigned int>::value;
	CHECK(x == true);

	x = ft::is_integral<unsigned long>::value;
	CHECK(x == true);

	x = ft::is_integral<unsigned long long>::value;
	CHECK(x == true);

	x = ft::is_integral<char>::value;
	CHECK(x == true);

	x = ft::is_integral<short>::value;
	CHECK(x == true);

	x = ft::is_integral<int>::value;
	CHECK(x == true);

	x = ft::is_integral<long>::value;
	CHECK(x == true);

	x = ft::is_integral<long long>::value;
	CHECK(x == true);

	x = ft::is_integral<wchar_t>::value;
	CHECK(x == true);


}
