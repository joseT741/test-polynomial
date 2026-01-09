#include <cassert>
#include <iostream>

#include <list.hpp>

int main()
{
    DList<int> list;

    assert(list.is_empty());

    list.insert(2);

    assert(!list.is_empty());
    assert(list.size() == 1);
    assert(list.get_first() == 2);
    assert(list.get_last() == 2);

    list.insert(1);

    assert(!list.is_empty());
    assert(list.size() == 2);
    assert(list.get_first() == 1);
    assert(list.get_last() == 2);

    list.append(3);

    assert(!list.is_empty());
    assert(list.size() == 3);
    assert(list.get_first() == 1);
    assert(list.get_last() == 3);

    for (int i = 0; i < 10; ++i)
    {
        list.append(list.get_last() + 1);
    }

    assert(!list.is_empty());
    assert(list.size() == 13);
    assert(list.get_first() == 1);
    assert(list.get_last() == 13);

    list.clear();

    assert(list.is_empty());

    for (int i = 0; i < 5; ++i)
    {
        list.append(i + 1);
    }
    
    assert(!list.is_empty());
    assert(list.size() == 5);
    assert(list.get_first() == 1);
    assert(list.get_last() == 5);

    return EXIT_SUCCESS;
}