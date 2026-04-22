#ifndef PLAYER_H
#define PLAYER_H
 
#include "vector.h"
 
class Player {
public:
    Player();
 
    Vector* getPassingHand();
    Vector* getRevealedCards();
    Vector* getPlayedCards();
    int getScore();
    int getPuddingCount();
 
private:
    Vector passing_hand;
    Vector revealed_cards;
    Vector played_cards;
    int score;
    int pudding_count;
};
 
#endif