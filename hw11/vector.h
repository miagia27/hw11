#ifndef VECTOR_H
#define VECTOR_H

#include "card.h"

class Vector {
public:
    Vector();

    int size();
    Card* at(int index);

    void push_back(Card *c);
    void remove(int index);

private:
    static const int MAX_SIZE = 50;
    Card* data[MAX_SIZE];
    int count;
};

#endif