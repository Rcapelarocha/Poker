#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <stdlib.h>  

int deckCount = 51;

typedef enum{
    CLUBS,
    DIAMONDS,
    HEARTS,
    SPADES
} Suit;

typedef enum {
    ACE = 1,
    TWO, THREE, FOUR, FIVE, SIX,
    SEVEN, EIGHT, NINE, TEN,
    JACK, QUEEN, KING
} Rank;

typedef struct {
    Suit suit;
    Rank rank;
} Card;

const char *suitNames[] = {"Clubs", "Diamonds", "Hearts", "Spades"};

const char *rankNames[] = {
    "Ace", "2", "3", "4", "5", "6", "7",
    "8", "9", "10", "Jack", "Queen", "King"
};

void shuffle(Card *deck){
        srand(time(NULL));
    for (int i = 52 - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void drawCards(Card *deck, Card *hand, int number){
    for(int i = 0;i<number;i++){
    hand[i] = deck[deckCount];
    deckCount--;
    }
}

Card mergeCards(Card *river, Card *hand, Card *handTotal){
    for(int i = 0;i<3;i++){
        handTotal[i] = river[i];
    }
    for(int j = 0;j<2;j++){
        handTotal[j+3] = hand[j];
    }
}

void sortRanks(int *ranks, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ranks[i] > ranks[j]) {
                int temp = ranks[i];
                ranks[i] = ranks[j];
                ranks[j] = temp;
            }
        }
    }
}

//-----------------------------CHECK FOR COMBINATIONS
bool checkPair(Card *handTotal){
    int pairCount = 0;

    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (handTotal[i].rank == handTotal[j].rank) {
                pairCount++;
            }
        }
    }

    if(pairCount == 1){
        return true;
    }
    else{
        return false;
    }
}

bool checkTwoPair(Card *handTotal){
    int pairCount = 0;

    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (handTotal[i].rank == handTotal[j].rank) {
                pairCount++;
            }
        }
    }

    if(pairCount == 2){
        return true;
    }
    else{
        return false;
    }
}

bool checkThreeOfKind(Card *handTotal) {
    for (int i = 0; i < 5; i++) {
        int count = 1; 

        for (int j = 0; j < 5; j++) {
            if (i != j && handTotal[i].rank == handTotal[j].rank) {
                count++;
            }
        }

        if (count == 3) {
            return true; 
        }
    }

    return false; 
}


bool checkStraight(Card *handTotal) {
    int ranks[5];

    for (int i = 0; i < 5; i++) {
        ranks[i] = handTotal[i].rank;
    }

    sortRanks(ranks, 5);

    if (ranks[4] == 13 && ranks[0] == 1 && ranks[1] == 10 && ranks[2] == 11 && ranks[3] == 12) {
        return true;
    }


    for (int i = 0; i < 4; i++) {
        if (ranks[i + 1] - ranks[i] != 1) {
            return false;
        }
    }

    return true;
}

bool checkFlush(Card *handTotal){
    int spade = 0;
    int club = 0;
    int heart = 0;
    int diamond = 0;

    for(int i = 0;i<5;i++){
        if(handTotal[i].suit == 0){
            club++;
        }
        if(handTotal[i].suit == 1){
            diamond++;
        }
        if(handTotal[i].suit == 2){
            heart++;
        }
        if(handTotal[i].suit == 3){
            spade++;
        }
    }

    if(spade == 5 || club == 5|| heart == 5 || diamond == 5){
        return true;
    }
    return false;
}

bool checkFullHouse(Card *handTotal) {
    int tripleRank = -1;
    int pairRank = -1;

    // Find a triple
    for (int i = 0; i < 5; i++) {
        int count = 1;
        for (int j = 0; j < 5; j++) {
            if (i != j && handTotal[i].rank == handTotal[j].rank) {
                count++;
            }
        }

        if (count == 3) {
            tripleRank = handTotal[i].rank;
        }
    }

    // Find a pair (with a different rank than the triple)
    for (int i = 0; i < 5; i++) {
        int count = 1;
        for (int j = 0; j < 5; j++) {
            if (i != j && handTotal[i].rank == handTotal[j].rank) {
                count++;
            }
        }

        if (count == 2 && handTotal[i].rank != tripleRank) {
            pairRank = handTotal[i].rank;
        }
    }

    return (tripleRank != -1 && pairRank != -1);
}

bool checkFourOfKind(Card *handTotal){
    for (int i = 0; i < 5; i++) {
        int count = 1; 

        for (int j = 0; j < 5; j++) {
            if (i != j && handTotal[i].rank == handTotal[j].rank) {
                count++;
            }
        }

        if (count == 4) {
            return true; 
        }
    }

    return false; 
}

bool checkStraightFlush(Card *handTotal){
    if(checkFlush(handTotal) && checkStraight(handTotal)){
        return true;
    }
    return false;
}

bool checkRoyalFlush(Card *handTotal){
    bool straightFlush = false;
    bool king = false;
    bool ace = false;
    if(checkStraightFlush(handTotal)){
        straightFlush = true;
    }
    for(int i = 0;i<5;i++){
        if(handTotal[i].rank == 13){
            king = true;
        }
        if(handTotal[i].rank == 1){
            ace = true;
        }
    }
    
    if(king && ace && straightFlush){
        return true;
    }
    return false;
}
//------------------------------Check Combination Score

int checkScore(Card *handTotal){
    int score;
    if(checkRoyalFlush(handTotal)){
        score = 9;
    }else if(checkStraightFlush(handTotal)){
        score = 8;
    }else if(checkFourOfKind(handTotal)){
        score = 7;
    }else if(checkFullHouse(handTotal)){
        score = 6;
    }else if(checkFlush(handTotal)){
        score = 5;
    }else if(checkStraight(handTotal)){
        score = 4;
    }else if(checkThreeOfKind(handTotal)){
        score = 3;
    }else if(checkTwoPair(handTotal)){
        score = 2;
    }else if(checkPair(handTotal)){
        score = 1;
    }else{                  //High Card
        score = 0;
    }

    return score;
}

int checkWin(int scorePlayer, int scoreDealer, Card handPlayer[], Card handDealer[]){
    if(scorePlayer > scoreDealer){
        return 1;   //Win
    }else if(scorePlayer == scoreDealer && scorePlayer == 0){   //Both High Card
        int highCardPlayer;
        int highCardDealer;

        if(handPlayer[0].rank > handPlayer[1].rank) {
            highCardPlayer = handPlayer[0].rank;
        }else{
            highCardPlayer = handPlayer[1].rank;
        }

        if(handDealer[0].rank > handDealer[1].rank) {
            highCardDealer = handDealer[0].rank;
        }else{
            highCardDealer = handDealer[1].rank;
        }

        if(highCardPlayer > highCardDealer){
            return 1; //Win
        }
    }else if(scorePlayer == scoreDealer){
        return 2; //Tie
    }

    return 0; //Loss

}

void printCombination(int score){
    if(score == 9){
     printf("Royal Flush");
    }else if(score == 8){
     printf("Straight Flush");
    }else if(score == 7){
     printf("Four of a Kind");
    }else if(score == 6){
     printf("Full House");
    }else if(score == 5){
        printf("Flush");
    }else if(score == 4){
     printf("Straight");
    }else if(score == 3){
     printf("Three of a Kind");
    }else if(score == 2){
        printf("Two Pair");
    }else if(score == 1){
        printf("Pair");    
    }else if(score == 0){
        printf("High Card");
    }
}

//------------------------------MAIN
int main(){
    int chips = 1000;
    int chipsToBet;
    int play = 1;

    while(play){
        int deckCount = 51;
        Card deck[52];
        int i = 0;

        //Create Deck
        for(int s = 1;s<5;s++){
            for(int r = 1;r<14;r++){
                deck[i].suit = (Suit)s;
                deck[i].rank = (Rank)r;
                i++;
            }
        }

        //Shuffle Deck
        shuffle(deck);
        
        //Create Hands of cards
        Card handPlayer[2];
        Card handDealer[2];
        drawCards(deck, handPlayer, 2);
        drawCards(deck, handDealer, 2);

        Card river[3];
        drawCards(deck, river, 3);

        Card handTotal1[5];
        Card handTotal2[5];
        mergeCards(river, handPlayer, handTotal1);
        mergeCards(river, handDealer, handTotal2);
        
        //Print Every Card in Deck
        /*
        for (int j = 0; j < 52; j++) {
        printf("Card %2d: Rank %2d, Suit %d\n", j + 1, deck[j].rank, deck[j].suit);
        }*/

        printf("Hand of Player:  %s of %s\n", rankNames[handPlayer[0].rank-1], suitNames[handPlayer[0].suit-1]);
        printf("Hand of Player:  %s of %s\n\n", rankNames[handPlayer[1].rank-1], suitNames[handPlayer[1].suit]);
        
        printf("River:  %s of %s\n", rankNames[river[0].rank-1], suitNames[river[0].suit-1]);
        printf("River:  %s of %s\n", rankNames[river[1].rank-1], suitNames[river[1].suit-1]);
        printf("River:  %s of %s\n\n", rankNames[river[2].rank-1], suitNames[river[2].suit-1]);

        printf("Chips: %d\n", chips);

        int result;

        while(1){
            printf("How much would you like to bet\n");
            result = scanf("%d", &chipsToBet);
            if (result == 1) {
                break;
            } else {
                printf("Invalid input.\n");
                 while (getchar() != '\n');
            }
        }
        chips = chips - chipsToBet;

        int scorePlayer = checkScore(handTotal1);
        int scoreDealer = checkScore(handTotal2);

        printf("\nHand of Dealer:  %s of %s\n", rankNames[handDealer[0].rank-1], suitNames[handDealer[0].suit-1]);
        printf("Hand of Dealer:  %s of %s\n\n", rankNames[handDealer[1].rank-1], suitNames[handDealer[1].suit-1]);

        printf("Player Score: ");
        printCombination(scorePlayer);
        printf("\nDealer Score: ");
        printCombination(scoreDealer);

        if(checkWin(scorePlayer, scoreDealer,handPlayer,handDealer) == 1){
            printf("\n\nWin\n");
            printf("\n-----------------------------------------------------------------------\n\n");
            chips = chips + (chipsToBet*2);
        }else if(checkWin(scorePlayer, scoreDealer,handPlayer,handDealer) == 0){
            printf("\n\nLost\n\n");
        }else{
            printf("\n\nTie\n\n");
            chips = chips + chipsToBet;
        }

        if(chips > 0){
            char again;
            printf("Chips: %d\n", chips);
            while(1){
                printf("Play Again? (Y/N)\n");
                scanf(" %c", &again);
                if(again == 'Y' || again == 'y' || again == 'N' || again == 'n'){
                    break;
                }else {
                printf("Invalid input.\n");
                }
            }
            printf("\n-----------------------------------------------------------------------\n\n");
            if(again == 'N' || again == 'n' ){
                play = 0;
            }
        }else{
            printf("Game Over: Not Enough Chips to Play");
            play = 0;
        }
    }

    printf("Game Finished");
    
    
    return 0;
    
}