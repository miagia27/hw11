#include "player.h"
 
Player::Player() {
    score = 0;
    pudding_count = 0;
}
 
Vector* Player::getPassingHand() {
    return &passing_hand;
}
 
Vector* Player::getRevealedCards() {
    return &revealed_cards;
}
 
Vector* Player::getPlayedCards() {
    return &played_cards;
}
 
int Player::getScore() {
    return score;
}
 
int Player::getPuddingCount() {
    return pudding_count;
}