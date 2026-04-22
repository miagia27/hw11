#include "card.h"

Card::Card() {
    sushi_type = "Tempura"; // default placeholder
    maki_count = 0;
}

string Card::getSushiType() {
    return sushi_type;
}

int Card::getMakiCount() {
    return maki_count;
}

void Card::setSushiType(string type) {
    sushi_type = type;
}

void Card::setMakiCount(int count) {
    maki_count = count;
}