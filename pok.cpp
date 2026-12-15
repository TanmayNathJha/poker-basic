#include <cstdint>
#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <cassert>
#include <chrono>
#include <string>
#include <sstream>
#include <cmath>
#define up(i,n) for(int i = 0; i < (n) ; i++)

using namespace std;
enum Rank {
    TWO = 2,
    THREE = 3,
    FOUR = 4,
    FIVE = 5,
    SIX = 6,
    SEVEN = 7,
    EIGHT = 8,
    NINE = 9,
    TEN = 10,
    JACK = 11,
    QUEEN = 12,
    KING = 13,
    ACE = 14
};
enum Suit{
    SPADES=1,
    CLUBS,
    DIAMONDS,
    HEARTS
};
enum HandRank {
    HIGH_CARD = 1,      // Value: 1
    PAIR,               // Value: 2
    TWO_PAIR,           // Value: 3
    THREE_OF_A_KIND,    // Value: 4
    STRAIGHT,           // Value: 5
    FLUSH,              // Value: 6
    FULL_HOUSE,         // Value: 7
    FOUR_OF_A_KIND,     // Value: 8
    STRAIGHT_FLUSH,     // Value: 9
    ROYAL_FLUSH         // Value: 10
};
enum Action{FOLD = 0, CALL=1,RAISE=2};
struct Card{
    Rank rank;
    Suit suit;
    //rank from 2-14 , 14 being ace, and suit also as int 1-4 ig for now
};

struct Hand{
    Card c1;
    Card c2;

    bool paired(){
        return c1.rank==c2.rank;
    }
    bool suited(){
        return c1.suit==c2.suit;
    }
};

struct Deck{
    vector<Card> cards;
    Deck (){
        for(int i = TWO; i<=ACE;i++){
            for(int j = SPADES; j<=HEARTS;j++){
                cards.push_back({static_cast<Rank>(i),static_cast<Suit>(j)});
            }
        }
    }
    void Shuffle(){
        random_device rd;
        mt19937 gen(rd());
        shuffle(cards.begin(),cards.end(),gen);
    }
    Card give_one(){
        Card c = cards.back();
        cards.pop_back();
        return c;
    }
};
struct Player{
    int chips;
    Hand hole_cards;
    bool folded;
    int current_bet;

    Player(){
        chips = 1000;
    }
    Player(int c){
        chips = c;
    }
};

struct Table{
    int pot;
    int players;
    int current_bet;
    vector<Card> community_cards;
    int winners;

};

long long score(Card cards[5],Hand hole){
    Card allcards[7];
    allcards[0]=(hole.c1);
    allcards[1]=(hole.c2);
    up(i,5){
        allcards[2+i] = cards[i];
    }
    sort(allcards,allcards+7, [](const Card& a, const Card& b) {
        return a.rank < b.rank;
    });
    int freqr[15] = {0};
    int freqs[5] = {0};
    for(int i = 0 ; i < 7 ; i++){
        freqr[allcards[i].rank]++;
        freqs[allcards[i].suit]++;
    }
    up(i,5){
        if(freqs[i] >= 5){
            //flush true here;
            Card temp[freqs[i]];
            int cnt = 0;
            up(j,7){
                if(allcards[6-j].suit == i){
                    temp[cnt++]=(allcards[6-j]);
                } //this rsorts it now
            }
            up(j,cnt-4){
                int x = temp[j].rank;
                if(temp[j+1].rank == x-1 && temp[j+2].rank == x-2 && temp[j+3].rank == x-3 && temp[j+4].rank == x-4){
                    // straight flush (no wheel) true
                    if(x==14){
                        // royal flush true
                        return 10000000000*10 + 100000000*14 + 1000000*13 + 10000*12 + 100*11 + 1*10;
                    }
                    else{
                        return 10000000000*9 + 100000000*(x) + 1000000*(x-1) + 10000*(x-2) + 100*(x-3) + 1*(x-4);
                    }
                }
            }
            if(temp[0].rank == 14 && temp[cnt-1].rank == 2 && temp[cnt-2].rank == 3 && temp[cnt-3].rank == 4 && temp[cnt-4].rank == 5){
                return 10000000000*9 + 100000000*(5) + 1000000*(4) + 10000*(3) + 100*(2) + 1*1;
            }
        }
    }
    up(i,15){
        if(freqr[i]==4){
            //quads
            int tempmax = 1;
            up(j,7){
                if(allcards[j].rank != i){
                    tempmax = max(static_cast<int>(allcards[j].rank),tempmax);
                }
            }
            return 10000000000*8 + 100000000*(i) + 1000000*(i) + 10000*(i) + 100*(i) + 1*(tempmax);
        }
    }
    int threes[2];
    int cthrees = 0;
    int twos[3];
    int ctwos = 0;
    up(i,15){
        if(freqr[i] == 3){
            threes[cthrees++]=(i);
        }
        if(freqr[i] == 2){
            twos[ctwos++]=(i);
        }
    }
    //full house type 1 check
    if(cthrees == 1 && ctwos>0){
        return 10000000000*7 + 100000000*(threes[0]) + 1000000*(threes[0]) + 10000*(threes[0]) + 100*(twos[ctwos-1]) + 1*(twos[ctwos-1]);
    }
    //full house type2
    if(cthrees == 2){
        return 10000000000*7 + 100000000*(threes[1]) + 1000000*(threes[1]) + 10000*(threes[1]) + 100*(threes[0]) + 1*(threes[0]);
    }
    up(i,5){
        if(freqs[i] >= 5){
            //flush true here;
            Card temp[freqs[i]];
            int cnt = 0;
            up(j,7){
                if(allcards[j].suit == i){
                    temp[cnt++] = (allcards[j]);
                }
            }

        int top5[5];
        int cnt2 = 0;
        up(j,7){
            if(cnt2==5){
                break;
            }
            else if(allcards[6-j].suit == i ){
                top5[cnt2++]=(allcards[6-j].rank);
                }
            }
        return 10000000000*6 + 100000000*(top5[0]) + 1000000*(top5[1]) + 10000*(top5[2]) + 100*(top5[3]) + 1*(top5[4]);
        }
    }
    up(i,9){
        if(freqr[14-i]>0 && freqr[13-i]>0 && freqr[12-i]>0 && freqr[11-i]>0 && freqr[10-i]>0){
            //straight (no wheel)
            return 10000000000*5 + 100000000*(14-i) + 1000000*(13-i) + 10000*(12-i) + 100*(11-i) + 1*(10-i);
        }
    }
    if(freqr[14]>0 && freqr[2]>0 &&freqr[3]>0 &&freqr[4]>0 &&freqr[5]>0 ){
        //wheel straight
        return 10000000000*5 + 100000000*(5) + 1000000*(4) + 10000*(3) + 100*(2) + 1*(1);
    }

    // trips check
    if(cthrees==1){
        int x = threes[cthrees-1];
        int temp[2];
        int cnt = 0;
        up(i,7){
            if(cnt == 2){
                break;
            }
            if(allcards[6-i].rank != x){
                temp[cnt++]=(allcards[6-i].rank);
            }
        }
        return 10000000000*4 + 100000000*(x) + 1000000*(x) + 10000*(x) + 100*(temp[0]) + 1*(temp[1]);
    }
    if(ctwos>1){
        int x1 = twos[ctwos-1];
        int x2 = twos[ctwos-2];
        int tempmax1 = 1;
        up(i,7){
            if(allcards[i].rank != x1 && allcards[i].rank != x2){
                tempmax1 = max(static_cast<int>(allcards[i].rank),tempmax1);
            }
        }
        return 10000000000*3 + 100000000*(x1) + 1000000*(x1) + 10000*(x2) + 100*(x2) + 1*(tempmax1);

    }
    if(ctwos == 1){
        int x1 = twos[0];
        int tempmax1=1,tempmax2 = 1,tempmax3 = 1;
        up(i,7){
            if(allcards[i].rank != x1){
                tempmax1 = max(static_cast<int>(allcards[i].rank),tempmax1);
            }
        }
        up(i,7){
            if(allcards[i].rank !=x1 && allcards[i].rank != tempmax1){
                tempmax2 = max(static_cast<int>(allcards[i].rank),tempmax2);
            }
        }
        up(i,7){
            if(allcards[i].rank !=x1 && allcards[i].rank != tempmax1 && allcards[i].rank != tempmax2){
                tempmax3 = max(static_cast<int>(allcards[i].rank),tempmax3);
            }
        }
        return 10000000000*2 + 100000000*(x1) + 1000000*(x1) + 10000*(tempmax1) + 100*(tempmax2) + 1*(tempmax3);
    }
    else{
        return 10000000000*1 + 100000000*(allcards[6].rank) + 1000000*(allcards[5].rank) + 10000*(allcards[4].rank) + 100*(allcards[3].rank) + 1*(allcards[2].rank);
    }
}

int bitscore(Hand const&hand ,  Card cards[5]){
    int m1 = 1024*1024 , m2 = m1/16 , m3 = m2/16 , m4 = m3/16 , m5 = m4/16 , m6 = m5/16;
    uint32_t suitbits[4] = {0};
    suitbits[hand.c1.suit-1] |= 1u << (hand.c1.rank-2);
    suitbits[hand.c2.suit-1] |= 1u << (hand.c2.rank-2);
    up(i,5){
        suitbits[cards[i].suit-1] |= 1u << (cards[i].rank-2);
    }
    uint32_t all = suitbits[0] | suitbits[1] | suitbits [2] | suitbits[3];
    //bitmasks ready
    up(i,4){
        uint32_t x = suitbits[i];
        if(__builtin_popcount(x) >= 5){
            //flush true
            //straight checker (not wheel)
            uint32_t y = x & (x<<1) & (x<<2) & (x<<3) & (x<<4);
            if(__builtin_popcount(y) > 0){
                uint32_t high =31 - __builtin_clz(y) + 2;
                if(high == 14){
                    //royal flush
                    return m1*10 + m2*14 + m3*13 + m4*12 + m5*11 + m6*10;
                }
                else{
                    //straight flush no wheel
                    return m1*9 + m2*(high) + m3*(high-1) + m4*(high-2) + m5*(high-3) + m6*(high-4);
                }
            }
            y = (x<<1) | (x>>12);
            y = y & (y<<1) & (y<<2) & (y<<3) & (y<<4);
            if(__builtin_popcount(y)>0){
                //high must be 5 now
                return m1*9 + m2*(5) + m3*(4) + m4*(3) + m5*(2) + m6*(1);
            }
            //flush is true, so full house or quads impossible so returning flush here is fine
            while(__builtin_popcount(x) > 5){
                x &= (x-1);
            }
            return m1*6 + x;
        }
    }//flush check done
    //quad check
    uint32_t quad = suitbits[0] & suitbits[1] & suitbits[2] & suitbits[3];
    if(__builtin_popcount(quad) == 1){
        //quads true
        uint32_t y = suitbits[0] | suitbits[1] | suitbits[2] | suitbits[3];
        return m1*8 + 16*(31-__builtin_clz(quad)) + (31-__builtin_clz(quad^y));
    }
    //full house check now
    uint32_t threes = (suitbits[0] & suitbits[1] & suitbits[2]) | (suitbits[0] & suitbits[1] & suitbits[3]) | (suitbits[0] & suitbits[3] & suitbits[2]) | (suitbits[3] & suitbits[1] & suitbits[2]);
    if(__builtin_popcount(threes) == 2){
        //full house of a type ig
        return m1*7 + 16*(31-__builtin_clz(threes)) + (31-__builtin_clz(threes & (threes&~(1u << (31 - __builtin_clz(threes))))));
    }
    uint32_t twos = (suitbits[0] & suitbits[1]) | (suitbits[0] & suitbits[2]) | (suitbits[0] & suitbits[3]) |(suitbits[2] & suitbits[1]) |(suitbits[3] & suitbits[1]) |(suitbits[2] & suitbits[3]);
    if(__builtin_popcount(threes) == 1 && __builtin_popcount(threes^twos) >0){
        return m1*7 + 16*(31-__builtin_clz(threes)) + (31-__builtin_clz(twos));
    } //full house other type done
    //flush already done above with straightflush
    //straight check now
    uint32_t straight = all & all <<1 & all <<2 & all << 3 & all<<4;
    if(__builtin_popcount(straight)>0){
        return m1*5 + (31-__builtin_clz(straight)) -1;
        //non wheel check done
    }
    uint32_t wheel = all << 1 | all >> 12;
    wheel = wheel & wheel <<1 & wheel <<2 & wheel << 3 & wheel<<4;
    if(__builtin_popcount(wheel) > 0){
        return m1* 5 + (31-__builtin_clz(wheel));
    }
    //trips check
    if(__builtin_popcount(threes)==1){
        return m1*4 + m2 * (31-__builtin_clz(threes)) + m3*(31-__builtin_clz(threes^all)) + 31-__builtin_clz((threes^all) & ((threes^all)&~(1u << (31 - __builtin_clz(threes^all)))));
    }
    // two pair check
    if(__builtin_popcount(twos) > 1){
        while(__builtin_popcount(twos) > 2){
            twos &= twos-1;
        }
        return m1*3 + m2*(31-__builtin_clz(twos)) + m3*(31-__builtin_clz((twos) & ((twos)&~(1u << (31 - __builtin_clz(twos)))))) + m4*(31-__builtin_clz(all^twos)) ;
    }
    //pair check
    if(__builtin_popcount(twos) == 1){
        all ^= twos;
        while(__builtin_popcount(all) > 3){
            all &= all-1;
        }
        return m1*2 + m2*(31 - __builtin_clz(twos)) + all;
    }
    //high card only now
    while(__builtin_popcount(all) > 5){
        all &= all-1;
    }
    return m1*1 + all;
}



struct equityResult{
    double winRate; // +1.00 for each win then
    double tieRate; // +1.00/k for each win where k people win
    double equity; //win rate + tie rate / n
};
//the players passed below will the be the table attribute players so it will include ourself as well
equityResult MonteCarlo(int const&players , Hand const&hole , vector<Card> const&community,int simulruns ){
    static thread_local mt19937 gen(random_device{}());
    bool used[52] = {false};
    used[(hole.c1.rank*4)-8 + hole.c1.suit-1] = true;
    used[(hole.c2.rank*4)-8 + hole.c2.suit-1] = true;
    up(i,community.size()){
        used[(community[i].rank*4)-8 + community[i].suit-1] = true;
    }
    long long wins = 0;
    long long ties = 0;
    Deck deck;
    Card filtered[50 - community.size()];
    int cnt = 0;
    up(i,52){
        if(!used[deck.cards[i].rank*4-8 + deck.cards[i].suit - 1]){
            filtered[cnt++]=(deck.cards[i]);
        }
    }
    double totalShare = 0.0;

    up(i,simulruns){
        Card simcommunity[5];
        up(i,community.size()){
            simcommunity[i] = community[i];
        }
        int k = 2 * (players - 1) + (5 - community.size());

        for(int i = 0; i < k; i++){
            uniform_int_distribution<int> dist(i, cnt - 1);   // both inclusive
            swap(filtered[i], filtered[dist(gen)]);
        } //deck shuffled
        Hand hands[players-1]; // players excpet me
        int idx = 0;
        int totalNeeded = 2 * (players-1) + (5 - static_cast<int>(community.size()));

        // After c1 dealing
        for(auto&h : hands){
            h.c1 = filtered[idx++];
        }

        // After c2 dealing
        for(auto&h : hands){
            h.c2 = filtered[idx++];
        }
        int idxx = community.size();
        while(idxx<5){
            simcommunity[idxx++]=(filtered[idx++]);
        }
        // no burns for now
        long long myscore = bitscore(hole,simcommunity);
        long long best = 0;
        int numbest = 0;
        up(j,players-1){
            long long s = bitscore(hands[j],simcommunity);
            if(s>best){
                best = s;
                numbest = 1;
            }
            else if(s==best){
                numbest++;
            }
        }
        if(myscore > best){
            wins++;
            totalShare += 1.0;
        }
        else if(myscore == best){
            ties++;
            totalShare += 1.0 / (numbest+1); //how much of the pot i get
        }
    }
    double winRate = static_cast<double>(wins) / simulruns;
    double tieRate = static_cast<double>(ties) / simulruns;
    return {winRate, tieRate, totalShare/simulruns};
}
// Include this AFTER MonteCarlo() and call runTests() from main().
#include <string>
#include <sstream>
#include <cmath>
#include <chrono>

Card parseCard(const std::string& s){
    int r = std::string("23456789TJQKA").find(s[0]) + 2;
    int su = std::string("scdh").find(s[1]) + 1;
    return {static_cast<Rank>(r), static_cast<Suit>(su)};
}

std::vector<Card> parseCards(const std::string& s){
    std::istringstream in(s);
    std::vector<Card> out;
    std::string t;
    while(in >> t) out.push_back(parseCard(t));
    return out;
}

struct TestCase{
    const char* type;
    const char* hole;
    const char* board;
    int players;        // including you
    double expected;    // equity in %
};

void runTests(){
    const int N = 10000;
    const TestCase tests[] = {
        {"preflop", "Ks Kh", "", 2, 82.396},
        {"preflop", "Js Ts", "", 2, 57.528},
        {"preflop", "As 5s", "", 2, 59.923},
        {"preflop", "Qd 7c", "", 2, 51.766},
        {"preflop", "6h 5h", "", 2, 43.133},
        {"preflop", "3c 3d", "", 2, 53.693},
        {"flush", "9s 4s", "As Ks 2s 7d 3h", 2, 98.182},
        {"flush", "Kh 2h", "Qh 9h 5h 3c 3d", 2, 96.465},
        {"flush", "7c 2d", "Ac Jc 8c 5c 3c", 2, 82.727},
        {"flush", "Ad 3d", "Kd Qd 8d 4d 2s", 2, 100.000},
        {"flush", "Th 2c", "Ah 9h 6h 4h", 2, 86.489},
        {"flush", "Qs Js", "8s 5s 2s", 2, 94.897},
        {"trips kicker", "Ah Kd", "7s 7c 7d 2h 4s", 2, 65.101},
        {"trips kicker", "8s 8h", "8d Ac 3h 2c 5d", 2, 82.525},
        {"trips kicker", "Ks Qh", "5s 5c 5d 9h 2s", 2, 51.364},
        {"trips kicker", "Ac 2d", "Js Jc Jd 4h 6s", 2, 56.616},
        {"trips kicker", "Td 9d", "Th Tc 3s 2h", 2, 95.295},
        {"trips kicker", "Ad 6c", "6s 6h Kc", 2, 95.274},
        {"wheel SF", "Ah 2h", "3h 4h 5h Ks Kc", 2, 99.899},
        {"six-high SF", "Ah 2h", "3h 4h 5h 6h Kc", 2, 95.556},
        {"royal board", "2c 3d", "As Ks Qs Js Ts", 2, 50.000},
        {"two trips", "9s 9h", "9d 4c 4s 4h", 2, 93.773},
        {"three pairs", "Ac Ad", "Ks Kh 7d 7c", 2, 83.983},
        {"quads on board", "As 2d", "8s 8h 8d 8c 3h", 2, 93.485},
        {"flop", "7s 4h", "8h Qh 2c", 2, 23.198},
        {"flop", "3s Td", "3d 7c Jh", 2, 58.245},
        {"flop", "2c Ts", "5h 2d 3h", 2, 47.793},
        {"flop", "8c 8d", "3s 5c 3h", 2, 72.279},
        {"flop", "Tc 8c", "2c Js 3c", 2, 56.818},
        {"flop", "5d Qs", "Jh 2c Js", 2, 42.105},
        {"flop", "Jh 8h", "2c 5d 2d", 2, 34.552},
        {"flop", "Tc 4s", "6d 8d 4h", 2, 53.688},
        {"flop", "Td 3c", "Js 6c Tc", 2, 69.271},
        {"flop", "Qc 4c", "3d Jh Js", 2, 41.608},
        {"flop", "Qs 5s", "7c 3d Tc", 2, 32.506},
        {"flop", "Kh 3s", "Js 2c Jc", 2, 46.269},
        {"flop", "5h 9c", "Qc Td 8c", 2, 37.916},
        {"flop", "Ah 7s", "9h Jh 7c", 2, 63.527},
        {"flop", "6c 5c", "Ad 4c Ks", 2, 26.016},
        {"flop", "Ah 5c", "3h Js 6c", 2, 47.226},
        {"flop", "Th 9c", "7h Kd 9s", 2, 73.716},
        {"flop", "6d Jd", "3s 3c Ts", 2, 33.992},
        {"flop", "8d 4d", "As 7h 4h", 2, 56.306},
        {"flop", "9c 8d", "2d Qd 3s", 2, 30.247},
        {"flop", "As Tc", "Js Ad 7s", 2, 86.893},
        {"flop", "7h Ks", "7d Jd 9c", 2, 60.776},
        {"flop", "Jh Ac", "9h 3s 3h", 2, 60.026},
        {"flop", "6h 9d", "Ks Qd 3s", 2, 27.865},
        {"flop", "2c Kd", "Ks 6c Qh", 2, 82.031},
        {"flop", "Js Qc", "9s 6d Kh", 2, 53.376},
        {"flop", "8s Qd", "7d 2h 9h", 2, 37.768},
        {"flop", "7d 4d", "Jc 3c 9c", 2, 18.106},
        {"turn", "2c 5h", "Ah 6d 4s 5c", 2, 54.829},
        {"turn", "8h Ac", "9c 3h 4d 9s", 2, 54.276},
        {"turn", "8h Tc", "6h 4s 8c Ad", 2, 70.490},
        {"turn", "6h Kh", "8d 7d Qc 8s", 2, 41.828},
        {"turn", "5d 4h", "3h 4c Ad Ac", 2, 69.622},
        {"turn", "Qd 5d", "2s 9c Jh 4c", 2, 25.726},
        {"turn", "6s 6d", "2s 4h 8d Td", 2, 62.189},
        {"turn", "7c Jc", "Js 7s 4s Ks", 2, 56.085},
        {"turn", "Ts Jc", "Qh Qc Kc 2c", 2, 59.629},
        {"turn", "9h Ah", "Qc Tc 8h Kc", 2, 39.942},
        {"turn", "8h Ac", "3d 9d Qs Ad", 2, 76.293},
        {"turn", "2c 5s", "3s 5h 9s 4d", 2, 64.289},
        {"turn", "3c 7h", "Jd 2c 3d 2s", 2, 60.373},
        {"turn", "Js 4h", "Td 3d 7c Jc", 2, 75.599},
        {"turn", "2h 3s", "5h Jc 8s 4h", 2, 20.878},
        {"turn", "Qs 6s", "7d Jd 7c 9d", 2, 27.397},
        {"turn", "3c Ac", "9c 9h 9d Kc", 2, 63.462},
        {"turn", "6c 3h", "4h 3d Kc 7h", 2, 54.213},
        {"turn", "Kc 6s", "9d Ks 4d Th", 2, 80.228},
        {"turn", "2h 5h", "Th 7c 4h Ks", 2, 26.494},
        {"turn", "Td 2h", "As Th 6c Qh", 2, 63.634},
        {"turn", "3h Ks", "6s Th 7c 4d", 2, 31.315},
        {"river", "7d Ah", "5d Td As Ts 7h", 2, 84.545},
        {"river", "Qs 5d", "Jc As 5s 5c 8h", 2, 97.626},
        {"river", "Kc 5d", "5s Th 9c 7d 2h", 2, 54.949},
        {"river", "2h Ad", "6h 9d 6s 5s Ks", 2, 40.707},
        {"river", "Jd 7d", "9s Kd Ad 7c 3h", 2, 59.394},
        {"river", "5d 3d", "Ac 9d 5s 7h 5h", 2, 93.990},
        {"river", "9d Jc", "Ad 2s Ac Qh 7d", 2, 38.030},
        {"river", "Ac Qh", "3h Qd 3c 8s Kh", 2, 77.172},
        {"river", "As 5s", "9d 4c 8c Qs 7h", 2, 29.343},
        {"river", "3h Kd", "8h 9h Ah Ac 4d", 2, 42.980},
        {"river", "4d 4s", "2h 4h Jh 9h Qh", 2, 33.636},
        {"river", "4h Jc", "Jd 9d Qd 7d Ac", 2, 39.091},
        {"river", "Tc Ac", "4s 2h 2s Kd Qh", 2, 47.121},
        {"river", "3d Th", "Kc 4s 8c 5s 5h", 2, 15.202},
        {"river", "2h 6s", "5h 6d Ts 5c Jh", 2, 58.788},
        {"river", "7s 6s", "Td 8d 4s 2c 7d", 2, 56.465},
        {"multiway", "As Ah", "", 3, 73.426},
        {"multiway", "Ks Qs", "", 3, 47.095},
        {"multiway", "7h 2s", "", 6, 8.606},
        {"multiway", "Jd Jc", "", 4, 49.170},
        {"multiway", "Ah Kh", "2h 7h 9s", 3, 57.298},
        {"multiway", "8s 8c", "8d Kh Qh", 4, 82.737},
        {"multiway", "2c 3d", "Ah Kh Qh Jh Th", 4, 25.000},
        {"multiway", "Ac 4d", "Ks Kh Kd Kc 2s", 5, 76.246},
        {"multiway", "Qc Qd", "Qs 7h 2d 3c", 5, 96.438},
        {"multiway", "9h 8h", "7h 6c 2d", 6, 34.128},
    };

    int total = 0, passed = 0;
    long long time = 0;
    for(const TestCase& t : tests){
        std::vector<Card> h = parseCards(t.hole);
        Hand hole = {h[0], h[1]};
        std::vector<Card> board = parseCards(t.board);

        auto start = std::chrono::steady_clock::now();
        double got = MonteCarlo(t.players, hole, board, N).equity * 100;
        auto end = std::chrono::steady_clock::now();
        long long us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        // allow 4 standard errors, at least 0.2
        time+=us;
        double p = t.expected / 100;
        double tol = std::max(0.2, 400 * std::sqrt(p * (1 - p) / N));
        bool ok = std::fabs(got - t.expected) <= tol;
        total++;
        passed += ok;

        std::cout << "time: " << us << " us\n"
                  << (ok ? "PASS" : "FAIL") << " #" << total << " [" << t.type << "] "
                  << t.hole << " | " << (board.empty() ? "preflop" : t.board)
                  << " | " << t.players << "p  got " << got
                  << "  expected " << t.expected << " +/- " << tol << "\n\n";
    }
    std::cout << passed << "/" << total << " passed" << std::endl;
    cout << "Total time" << time;
}

int main(){
    runTests();
}
