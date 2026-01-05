#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
using namespace std;

enum Suit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum Rank { ACE = 1, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING };

struct Card {
    Suit suit;
    Rank rank;
    
    Card(Suit s, Rank r) : suit(s), rank(r) {}
    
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
        // Create standard 52-card deck
        for (int s = HEARTS; s <= SPADES; s++) {
            for (int r = ACE; r <= KING; r++) {
                cards.push_back(Card(static_cast<Suit>(s), static_cast<Rank>(r)));
            }
        }
        shuffle();
    }
    
    void shuffle() {
        srand(time(0));
        random_shuffle(cards.begin(), cards.end());
    }
    
    Card dealCard() {
        if (cards.empty()) {
            reset();  // Auto-reshuffle when deck runs out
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
    
    int getValue() const {
        int value = 0;
        int aces = 0;
        
        // First, count non-ace cards and count aces
        for (const Card& card : cards) {
            if (card.rank == ACE) {
                aces++;
            } else {
                value += card.getValue();
            }
        }
        
        // Handle aces (1 or 11)
        for (int i = 0; i < aces; i++) {
            if (value + 11 <= 21) {
                value += 11;  // Use ace as 11
            } else {
                value += 1;   // Use ace as 1
            }
        }
        
        return value;
    }
    
    bool isBust() const {
        return getValue() > 21;
    }
    
    bool isBlackjack() const {
        return cards.size() == 2 && getValue() == 21;
    }
    
    void display(bool hideFirst = false) const {
        for (size_t i = 0; i < cards.size(); i++) {
            if (hideFirst && i == 0) {
                cout << "[??] ";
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

// Test the foundation
int main() {
    cout << "=== BLACKJACK CARD FOUNDATION TEST ===" << endl;
    
    Deck deck;
    Hand hand;
    
    // Deal a few test cards
    for (int i = 0; i < 5; i++) {
        Card card = deck.dealCard();
        hand.addCard(card);
        cout << "Dealt: " << card.toString() << " (Value: " << card.getValue() << ")" << endl;
    }
    
    cout << "\nHand: ";
    hand.display();
    cout << endl;
    
    cout << "Hand value: " << hand.getValue() << endl;
    cout << "Is blackjack: " << (hand.isBlackjack() ? "Yes" : "No") << endl;
    cout << "Is bust: " << (hand.isBust() ? "Yes" : "No") << endl;
    
    return 0;
}