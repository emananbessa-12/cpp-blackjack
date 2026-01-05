#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <random>
using namespace std;

enum Suit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum Rank { ACE = 1, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING };

struct Card {
    Suit suit;
    Rank rank;
    
    Card(Suit s, Rank r) : suit(s), rank(r) {}
    
    // Calculate card value for Blackjack (face cards = 10, Ace handled separately)
    int getValue() const {
        if (rank >= JACK) return 10;  // Face cards worth 10
        return rank;  // Number cards worth face value (Ace=1 for now)
    }
    
    string toString() const {
        string ranks[] = {"", "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
        string suits[] = {"♥", "♦", "♣", "♠"};
        return ranks[rank] + suits[suit];
    }
};

class Deck {
private:
    vector<Card> cards;
    
public:
    Deck() {
        reset();
    }
    
    void reset() {
        cards.clear();
        // Create standard 52-card deck (4 suits × 13 ranks)
        for (int s = HEARTS; s <= SPADES; s++) {
            for (int r = ACE; r <= KING; r++) {
                cards.push_back(Card(static_cast<Suit>(s), static_cast<Rank>(r)));
            }
        }
        shuffle();
    }
    
    void shuffle() {
        // Modern C++ random shuffling (replaces deprecated random_shuffle)
        random_device rd;
        mt19937 g(rd());
        std::shuffle(cards.begin(), cards.end(), g);
    }
    
    Card dealCard() {
        if (cards.empty()) {
            reset();  // Auto-reshuffle when deck runs out (like multiple decks)
        }
        Card card = cards.back();
        cards.pop_back();
        return card;
    }
    
    int size() const {
        return cards.size();
    }
};

class Hand {
private:
    vector<Card> cards;
    
public:
    void addCard(const Card& card) {
        cards.push_back(card);
    }
    
    void clear() {
        cards.clear();
    }
    
    // Smart Ace handling: Aces count as 11 unless that would bust, then count as 1
    int getValue() const {
        int value = 0;
        int aces = 0;
        
        // First pass: count non-ace cards and count aces separately
        for (const Card& card : cards) {
            if (card.rank == ACE) {
                aces++;
            } else {
                value += card.getValue();
            }
        }
        
        // Second pass: add aces optimally (11 if possible, otherwise 1)
        for (int i = 0; i < aces; i++) {
            if (value + 11 <= 21) {
                value += 11;  // Use ace as 11 (soft hand)
            } else {
                value += 1;   // Use ace as 1 (hard hand)
            }
        }
        
        return value;
    }
    
    bool isBust() const {
        return getValue() > 21;
    }
    
    // Blackjack = 21 with exactly 2 cards (Ace + 10-value card)
    bool isBlackjack() const {
        return cards.size() == 2 && getValue() == 21;
    }
    
    // Display hand with option to hide dealer's first card
    void display(bool hideFirst = false) const {
        for (size_t i = 0; i < cards.size(); i++) {
            if (hideFirst && i == 0) {
                cout << "[??] ";  // Hidden card during play
            } else {
                cout << "[" << cards[i].toString() << "] ";
            }
        }
        
        if (!hideFirst) {
            cout << " (Value: " << getValue() << ")";
        }
    }
    
    size_t size() const {
        return cards.size();
    }
};

class BlackjackGame {
private:
    Deck deck;
    Hand playerHand;
    Hand dealerHand;
    int playerMoney;
    int currentBet;
    
public:
    BlackjackGame() : playerMoney(1000), currentBet(0) {}
    
    // Display current game state (hide dealer's first card during play)
    void displayTable() {
        system("clear");
        cout << "=== BLACKJACK TABLE ===" << endl;
        cout << "Money: $" << playerMoney << " | Bet: $" << currentBet << endl << endl;
        
        cout << "Dealer: ";
        dealerHand.display(true);  // Hide first card during play
        cout << endl << endl;
        
        cout << "Player: ";
        playerHand.display();
        cout << endl << endl;
    }
    
    // Show final results with all cards revealed
    void displayFinalTable() {
        system("clear");
        cout << "=== FINAL RESULTS ===" << endl;
        cout << "Money: $" << playerMoney << " | Bet: $" << currentBet << endl << endl;
        
        cout << "Dealer: ";
        dealerHand.display();  // Show all cards
        cout << endl << endl;
        
        cout << "Player: ";
        playerHand.display();
        cout << endl << endl;
    }
    
    // Handle betting with input validation
    bool placeBet() {
        cout << "Current money: $" << playerMoney << endl;
        cout << "Enter bet amount (or 0 to quit): $";
        cin >> currentBet;
        
        if (currentBet == 0) return false;  // Player wants to quit
        
        if (currentBet > playerMoney) {
            cout << "You don't have enough money! Try a smaller bet." << endl;
            return placeBet();  // Recursive retry
        }
        
        if (currentBet < 1) {
            cout << "Minimum bet is $1!" << endl;
            return placeBet();  // Recursive retry
        }
        
        return true;
    }
    
    // Deal initial 2 cards to both player and dealer
    void dealInitialCards() {
        playerHand.clear();
        dealerHand.clear();
        
        // Standard deal: alternating player-dealer-player-dealer
        playerHand.addCard(deck.dealCard());
        dealerHand.addCard(deck.dealCard());
        playerHand.addCard(deck.dealCard());
        dealerHand.addCard(deck.dealCard());
    }
    
    // Player's turn: hit, stand, or double down
    void playerTurn() {
        char choice;
        while (true) {
            displayTable();
            
            if (playerHand.isBust()) {
                cout << "BUST! You went over 21!" << endl;
                break;
            }
            
            cout << "Choose: (h)it, (s)tand, (d)ouble down: ";
            cin >> choice;
            
            if (choice == 'h' || choice == 'H') {
                playerHand.addCard(deck.dealCard());
                cout << "You drew a card!" << endl;
            } 
            else if (choice == 's' || choice == 'S') {
                cout << "You stand with " << playerHand.getValue() << endl;
                break;
            }
            else if (choice == 'd' || choice == 'D') {
                // Double down: only on first two cards, double bet, take exactly one more card
                if (playerHand.size() == 2 && currentBet <= playerMoney) {
                    currentBet *= 2;  // Double the bet
                    playerHand.addCard(deck.dealCard());
                    cout << "Doubled down! Bet is now $" << currentBet << endl;
                    break;  // Must stand after doubling
                } else {
                    cout << "Can't double down now!" << endl;
                }
            }
            else {
                cout << "Invalid choice!" << endl;
            }
        }
    }
    
    // Dealer AI: must hit on 16 or less, must stand on 17 or more (standard casino rules)
    void dealerTurn() {
        while (dealerHand.getValue() < 17) {
            dealerHand.addCard(deck.dealCard());
        }
    }
    
    // Calculate winner and update money
    void determineWinner() {
        displayFinalTable();
        
        int playerValue = playerHand.getValue();
        int dealerValue = dealerHand.getValue();
        bool playerBlackjack = playerHand.isBlackjack();
        bool dealerBlackjack = dealerHand.isBlackjack();
        
        cout << "=== RESULTS ===" << endl;
        
        // Check all win/lose conditions in priority order
        if (playerHand.isBust()) {
            cout << "You BUST! Dealer wins." << endl;
            playerMoney -= currentBet;
        }
        else if (dealerHand.isBust()) {
            cout << "Dealer BUST! You win!" << endl;
            playerMoney += currentBet;
        }
        else if (playerBlackjack && !dealerBlackjack) {
            cout << "BLACKJACK! You win 3:2!" << endl;
            playerMoney += (currentBet * 3) / 2;  // 3:2 payout for natural blackjack
        }
        else if (dealerBlackjack && !playerBlackjack) {
            cout << "Dealer has Blackjack! You lose." << endl;
            playerMoney -= currentBet;
        }
        else if (playerBlackjack && dealerBlackjack) {
            cout << "Both have Blackjack! Push (tie)." << endl;
            // No money change on push
        }
        else if (playerValue > dealerValue) {
            cout << "You win! " << playerValue << " beats " << dealerValue << endl;
            playerMoney += currentBet;
        }
        else if (dealerValue > playerValue) {
            cout << "Dealer wins! " << dealerValue << " beats " << playerValue << endl;
            playerMoney -= currentBet;
        }
        else {
            cout << "Push! Tied at " << playerValue << endl;
            // No money change on push
        }
        
        cout << "Your money: $" << playerMoney << endl << endl;
    }
    
    // Main game loop
    void play() {
        cout << "Welcome to Blackjack!" << endl;
        cout << "You start with $" << playerMoney << endl;
        cout << "Get as close to 21 as possible without going over!" << endl << endl;
        
        while (playerMoney > 0) {
            if (!placeBet()) break;  // Player chose to quit
            
            dealInitialCards();
            
            // Check for natural blackjacks (no playing needed)
            if (playerHand.isBlackjack() || dealerHand.isBlackjack()) {
                determineWinner();
            } else {
                // Normal gameplay: player turn, then dealer turn if player didn't bust
                playerTurn();
                if (!playerHand.isBust()) {
                    dealerTurn();
                }
                determineWinner();
            }
            
            // Check if player is broke
            if (playerMoney <= 0) {
                cout << "You're out of money! Game over!" << endl;
                break;
            }
            
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
        }
        
        cout << "Thanks for playing! Final money: $" << playerMoney << endl;
    }
};

int main() {
    BlackjackGame game;
    game.play();
    return 0;
}