/*
 * game.cpp
 * CS11 Sushi Go
 */
 
#include "game.h"
 
// Constructor: reads entire deck from file including Chopsticks
Game::Game(string filename, string play_chopsticks){
    if(play_chopsticks == "true"){
        this->play_chopsticks = true;
    } else {
        this->play_chopsticks = false;
    }
 
    ifstream infile(filename);
    if(!infile){
        cerr << "ERROR: could not open file\n";
        exit(EXIT_FAILURE);
    }
 
    string header;
    getline(infile, header);
 
    string type;
 
    while(getline(infile, type)){
        if(type.empty()) continue;
 
        Card* c = new Card();
 
        if(type.substr(0, 4) == "Maki"){
            c->setSushiType("Maki");
            string pip_str = type.substr(4);
            int start = 0;
            while(start < (int)pip_str.size() &&
                  (pip_str[start] == ' ' || pip_str[start] == '\t')){
                start++;
            }
            c->setMakiCount(stoi(pip_str.substr(start)));
        } else {
            c->setSushiType(type);
        }
 
        deck.push_back(c);
    }
 
    infile.close();
}
 
void Game::playGame(){
    int card_index;
 
    for(int round = 0; round < ROUNDS; round++){
 
        /* ----------- DEAL 9 CARDS TO EACH PLAYER (skip Chopsticks) ----------- */
        int deck_index = 0;
 
        for(int p = 0; p < PLAYER_COUNT; p++){
            int dealt = 0;
            while(dealt < CARD_HAND){
                if(deck.at(deck_index)->getSushiType() == "Chopsticks"){
                    deck_index++;
                    continue;
                }
                players[p].getPassingHand()->push_back(deck.at(deck_index));
                deck_index++;
                dealt++;
            }
        }
 
        /* ----------- PLAY 9 TURNS ----------- */
        for(int turn = 0; turn < CARD_HAND; turn++){
 
            for(int player = 0; player < PLAYER_COUNT; player++){
                board.drawBoard(players, player);
 
                cout << " Player " << player + 1 << ", select a card: ";
                cin >> card_index;
 
                if(!cin){
                    cerr << " INVALID INPUT: No game for you!\n";
                    exit(EXIT_FAILURE);
                }
 
                Vector* hand = players[player].getPassingHand();
                int idx = card_index - 1;
 
                if(idx < 0 || idx >= hand->size()){
                    cerr << " INVALID CARD INDEX\n";
                    exit(EXIT_FAILURE);
                }
 
                Card* chosen = hand->at(idx);
                players[player].getRevealedCards()->push_back(chosen);
                hand->remove(idx);
            }
 
            /* ----------- REVEAL SELECTED CARDS ----------- */
            for(int i = 0; i < PLAYER_COUNT; i++){
                int p = (i +1) % PLAYER_COUNT;
                Vector* revealed   = players[p].getRevealedCards();
                Vector* boardCards = players[p].getPlayedCards();
 
                for(int i = 0; i < revealed->size(); i++){
                    boardCards->push_back(revealed->at(i));
                }
                while(revealed->size() > 0){
                    revealed->remove(0);
                }
            }
 
            /* ----------- PASS HANDS TO THE RIGHT ----------- */
            // Each player[p] passes their hand to player[p+1].
            // So player[p] RECEIVES from player[p-1].
            // Save last player's hand, shift right, restore into player[0].
 
            // Save last player's hand
            Vector temp;
            Vector* last = players[PLAYER_COUNT - 1].getPassingHand();
            for(int i = 0; i < last->size(); i++){
                temp.push_back(last->at(i));
            }
 
            // shift: player[p] gets player[p-1]'s hand
            for(int p = PLAYER_COUNT - 1; p > 0; p--){
                Vector* dst = players[p].getPassingHand();
                Vector* src = players[p - 1].getPassingHand();
                while(dst->size() > 0){ dst->remove(0); }
                for(int i = 0; i < src->size(); i++){
                    dst->push_back(src->at(i));
                }
            }
 
            // player[0] gets the saved last player hand
            Vector* first = players[0].getPassingHand();
            while(first->size() > 0){ first->remove(0); }
            for(int i = 0; i < temp.size(); i++){
                first->push_back(temp.at(i));
            }
        }
 
        break; // keep for Part I — remove in Part II
 
        /*   TODO (Part II): Remove the above break              */
        /*   TODO (Part II): Update scores                       */
        /*   TODO (Part II): Call board.drawScore(players);      */
        /*   TODO (Part II): Prompt for next round
        if(round < 2){
            cout << " End of round! Ready for Round "
                 << round + 2 << " ? (y/n): ";
            cin >> play_on;
            if(play_on != "y"){
                break;
            }
        }                                                        */
 
        /*   TODO (Part II): Reset for next round                */
 
    } // end round loop
 
    /*   TODO (Part II): Score pudding and declare winner        */
    /*   TODO (Part II): Call board.drawWinner(players, winner); */
 
} // end playGame()
 
Game::~Game(){
    for(int i = 0; i < deck.size(); i++){
        delete deck.at(i);
    }
}
    /*-----------------------------------------------*/
    /*   TODO (Parts I and II): CLEAN UP THE GAME    */
    /*                                               */
    /*   Make sure you are passing valgrind.         */
    /*-----------------------------------------------*/ 
