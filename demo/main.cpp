#include <iostream>
#include <sstream>
#include <string>

#include "tuple_lib/tuple.h"

int main()
{
    using tuple_lib::Tuple;
    using tuple_lib::get;
    using tuple_lib::make_tuple;
    using tuple_lib::print_tuple;

    Tuple<int, double, std::string> mixed(42, 3.14, "template tuple");
    std::cout << "Mixed tuple: ";
    print_tuple(mixed);
    std::cout << '\n';

    std::cout << "get<0>: " << get<0>(mixed) << '\n';
    std::cout << "get<1>: " << get<1>(mixed) << '\n';
    std::cout << "get<2>: " << get<2>(mixed) << '\n';

    auto generated = make_tuple('A', true, 2026);
    std::cout << "Tuple from make_tuple: ";
    print_tuple(generated);
    std::cout << '\n';

    Tuple<> empty;
    std::cout << "Empty tuple specialization, size = " << empty.size() << ", value = ";
    print_tuple(empty);
    std::cout << '\n';

    get<2>(mixed) = "changed through get";
    std::cout << "After modifying get<2>: ";
    print_tuple(mixed);
    std::cout << '\n';

    return 0;
}
