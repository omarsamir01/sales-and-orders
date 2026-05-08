#ifndef CART_H
#define CART_H

#include <string>
#include <vector>

struct CartLine {
    std::string itemId;
    int         qty = 0;
};

struct Cart {
    std::vector<CartLine> lines;
};

#endif
