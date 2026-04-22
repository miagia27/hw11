#ifndef CARD_H
#define CARD_H

#include <string>
using namespace std;

class Card {
public:
    Card();

    string getSushiType();
    int getMakiCount();

    void setSushiType(string type);
    void setMakiCount(int count);

private:
    string sushi_type;
    int maki_count;
};

#endif