#include "vector.h"

Vector::Vector() {
    count = 0;
}

int Vector::size() {
    return count;
}

Card* Vector::at(int index) {
    if (index < 0 || index >= count) {
        return nullptr;
    }
    return data[index];
}

void Vector::push_back(Card *c) {
    if (count < MAX_SIZE) {
        data[count] = c;
        count++;
    }
}

void Vector::remove(int index) {
    if (index < 0 || index >= count) return;

    for (int i = index; i < count - 1; i++) {
        data[i] = data[i + 1];
    }
    count--;
}