#include "tree.h"
#include <iostream>
#include <iomanip>

void print_selection(const selection& s)
{
    std::cout << "Size: " << s.size() << '\n';

    for (std::size_t i = 0; i < s.size(); ++i)
    {
        if (auto r = s[i].lock())
            std::cout << *r << '\n';
        else
            std::cout << "[expired]\n";
    }
}

int main()
{
    std::cout << std::defaultfloat
              << std::setprecision(6);

    {
        tree t;

        t.insert(route("Moscow", 50, 80));
        t.insert(route("Tver", 30, 45));
        t.insert(route("Ryazan", 70, 100));
        t.insert(route("Kaluga", 20, 35));
        t.insert(route("Tula", 40, 60));
        t.insert(route("Vladimir", 60, 90));
        t.insert(route("Yaroslavl", 80, 120));

        std::cout << "Tree size: " << t.size() << '\n';
        std::cout << "Tree height: " << t.height() << '\n';

        std::cout << "\nInorder:\n";
        print_selection(t.inorder());

        std::cout << "\nReverse order:\n";
        print_selection(t.reverse_order());

        len_criterion cr(45);

        selection s = t.select(cr);

        std::cout << "\nLength < 45:\n";
        print_selection(s);

        std::cout << "\nRemove route 30:\n";
        std::cout << t.remove(route(30)) << '\n';

        std::cout << "\nOld selection:\n";
        print_selection(s);

        std::cout << "\nTree after removal:\n";
        print_selection(t.inorder());

        std::cout << "\nTree size: "
                  << t.size() << '\n';

        std::cout << "Alive routes: "
                  << route::cnt() << '\n';
    }

    std::cout << "\nAlive after destruction: "
              << route::cnt() << '\n';

    return 0;
}