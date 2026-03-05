//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <iostream>
#include <vector>
#include <random>
#include <string>
#include <algorithm>
#include <chrono>
#include <thread>

using namespace std;


//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

class card {

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    private:

    const int swordvalue = 1;
    const int stickvalue = 2;
    const int cupvalue = 3;
    const int moneyvalue = 4;

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    public:

    bool v_p(const vector<int>& list, int p) {
        int s_l = list.size();
        for (int i = 0; i < s_l; i++) {
            if (p == list[i]) {
                return false;
            }
        }

        return true;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    

    int random_n(int min, int MAX) {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> distribuzione(min, MAX);
        int CasualNumber = distribuzione(gen);
        return CasualNumber;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    vector<int> mischia() {
        vector<int> bunch;

        while (bunch.size() < 40) {
            int nc = random_n(1, 40);
            if (v_p(bunch, nc)) {
                bunch.push_back(nc);
            }
        }

        return bunch;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    int cardType(int n) {
        int t_c;
        if (n <= 10) {
            t_c = swordvalue;
        } else if (n > 10 && n <= 20) {
            t_c = stickvalue;
        } else if (n > 20 && n <= 30) {
            t_c = cupvalue;
        } else if (n > 30 && n <= 40) {
            t_c = moneyvalue;
        }

        return t_c;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    int cardValue(int n) {
        return (n % 10 == 0) ? 10 : n % 10;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    int cardPoints(int n) {
        int P = 0; 

        switch (cardValue(n)) {
            case 6: 
                P = 2; 
                break;
            case 7: 
                P = 3; 
                break;
            case 8: 
                P = 4; 
                break;
            case 9: 
                P = 10; 
                break;
            case 10: 
                P = 11; 
                break;
            default:
                P = 0;
            break;
        }


        return P;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    int totalPoints(vector<int> loot) {
        int SL = loot.size();
        int TLP = 0;

        for (int i = 0; i < SL; i++) {
            int PC = cardPoints(loot[i]);
            TLP += PC;
        }

        return TLP;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    void print(const string& text) {
        cout << text << endl;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    void print_card(int card) {
        string tip_string;
        string val_string;
        int tip = cardType(card);
        int vV = cardValue(card);

        switch (tip) {
            case 1:
                tip_string = "spade";
                break;
            case 2:
                tip_string = "bastoni";
                break;
            case 3:
                tip_string = "coppe";
                break;
            case 4:
                tip_string = "denari";
                break;
            default:
            break;
        }

        switch (vV) {
            case 1:
                val_string = "due";
                break;
            case 2:
                val_string = "quattro";
                break;
            case 3:
                val_string = "cinque";
                break;
            case 4:
                val_string = "sei";
                break;
            case 5:
                val_string = "sette";
                break;
            case 6:
                val_string = "donna";
                break;
            case 7:
                val_string = "cavallo";
                break;
            case 8:
                val_string = "re";
                break;
            case 9:
                val_string = "tre";
                break;
            case 10:
                val_string = "asso";
                break;
            default:
            break;
        }

        string word_to_print = val_string + " di " + tip_string;
        print(word_to_print);
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    int name_card_reverse(string v_cV, string t_cV) {
        int nv = -1;
        int tv = -1;

        
        if (v_cV == "due") nv = 1;
        else if (v_cV == "quattro") nv = 2;
        else if (v_cV == "cinque") nv = 3;
        else if (v_cV == "sei") nv = 4;
        else if (v_cV == "sette") nv = 5;
        else if (v_cV == "donna") nv = 6;
        else if (v_cV == "cavallo") nv = 7;
        else if (v_cV == "re") nv = 8;
        else if (v_cV == "tre") nv = 9;
        else if (v_cV == "asso") nv = 10;

        // Tipi
        if (t_cV == "spade") tv = 1;
        else if (t_cV == "bastoni") tv = 2;
        else if (t_cV == "coppe") tv = 3;
        else if (t_cV == "denari") tv = 4;

        if (nv == -1 || tv == -1) {
            return -1;
        }

        return tv * 10 + nv - 10; 
    }


    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    void print_mazzo(vector<int> mazzo) {
        for (int card : mazzo) {
            print_card(card);
        }
    }
};

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

class game : public card {
    public:

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    int Trump(const vector<int>& MM) {
        print("la briscola è:  ");
        print_card(MM.back());
        return cardType(MM.back());
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    bool won_the_trick_shooter_n1(int n1, int n2, int briscola) {
        if (cardType(n1) == briscola && cardType(n2) != briscola) {
            return true;
        } 
        if (cardType(n2) == briscola && cardType(n1) != briscola) {
            return false;
        } 
        if ((cardType(n1) != briscola && cardType(n2) != briscola) || (cardType(n1) == briscola && cardType(n2) == briscola)) {
            if (cardType(n1) != cardType(n2)) {
                return true; 
            } else {
                return cardValue(n1) > cardValue(n2); 
            }
        }
        return false; 
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    bool won_the_trick_shooter_n2(int n1, int n2, int briscola) {
        if (cardType(n1) == briscola && cardType(n2) != briscola) {
            return true;
        } 
        if (cardType(n2) == briscola && cardType(n1) != briscola) {
            return false;
        } 
        if ((cardType(n1) != briscola && cardType(n2) != briscola) || (cardType(n1) == briscola && cardType(n2) == briscola)) {
            if (cardType(n1) != cardType(n2)) {
                return false; 
            } else {
                return cardValue(n1) > cardValue(n2); 
            }
        }
        return false; 
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    pair<vector<int>, vector<int>> give_the_cards_winner_trick_n1(vector<int>& CardVector, int n_m, vector<int>& Player1Card, vector<int>& Player2Card) {


        switch (n_m) {
            case 1:
                for (int i = 0; i < 3; i++) {
                    if (!CardVector.empty()) {
                        Player1Card.push_back(CardVector.front());
                        CardVector.erase(CardVector.begin());
                    }
                }

                for (int i = 0; i < 3; i++) {
                    if (!CardVector.empty()) {
                        Player2Card.push_back(CardVector.front());
                        CardVector.erase(CardVector.begin());
                    }
                }

                break;
            default:
                
                if (!CardVector.empty()) {
                    Player1Card.push_back(CardVector.front());
                    CardVector.erase(CardVector.begin());
                }

                if (!CardVector.empty()) {
                    Player2Card.push_back(CardVector.front());
                    CardVector.erase(CardVector.begin());
                }

            break;
            

        }

        return {Player1Card, Player2Card};  
    }

    

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    pair<vector<int>, vector<int>> give_the_cards_winner_trick_n2(vector<int>& CardVector, int n_m, vector<int>& Player1Card, vector<int>& Player2Card) {


    switch (n_m) {
        case 1:
            for (int i = 0; i < 3 && !CardVector.empty(); i++) {
                Player2Card.push_back(CardVector.front());
                CardVector.erase(CardVector.begin());
            }

            for (int i = 0; i < 3 && !CardVector.empty(); i++) {
                Player1Card.push_back(CardVector.front());
                CardVector.erase(CardVector.begin());
            }
            break;

        default:
            if (!CardVector.empty()) {
                Player2Card.push_back(CardVector.front());
                CardVector.erase(CardVector.begin());
            }

            if (!CardVector.empty()) {
                Player1Card.push_back(CardVector.front());
                CardVector.erase(CardVector.begin());
            }
        break;
    }

    return {Player1Card, Player2Card};
}

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    void give_the_cards_winner(bool winner, vector<int>& loot1, vector<int>& loot2, int c1, int c2) {
        if (winner) {
            loot1.push_back(c1);
            loot1.push_back(c2);
        } else if (!winner) {
            loot2.push_back(c1);
            loot2.push_back(c2);
        }
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    bool name_the_winner(vector<int> mazzo, vector<int> loot1, vector<int> loot2) {

        if (!mazzo.empty()) {
            return false;
        }

        int PP1 = totalPoints(loot1);
        int PP2 = totalPoints(loot2);

        if (PP1 > PP2) {
            cout << "Andrew ha vinto la partita";
            return true;
            
        } else if (PP2 > PP1) {
            cout << "Geppetto ha vinto la partita";
            return true;
            
        } else if (PP2 == PP1) {
            cout << "patta";
            return true;
            
        }

        return false;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    void print_win_trick_name(bool winner) {
        if(winner) {
            print("Andrew ha vinto la mano");
        } else if (!winner) {
            print("Geppetto ha vinto la mano");
        }

        cout << endl;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    int pick_card() {
        string n1;
        string n2;
        print("valore carta??");
        cin >> n1;
        print("tipo carta??");
        cin >> n2;

        cout << endl << endl;
        
        return name_card_reverse(n1, n2);
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    bool dinamic(vector<int>& mazzo_p, vector<int>& loot1, vector<int>& loot2, int first, const int briscola, int m, vector<int>& cipdg1, vector<int>& cipdg2) {
        int ncp1;
        int ncp2;
        int card_shot1;
        int card_shot2;
        bool condition_n1 = true;
        bool condition_n2 = true;  
        
        bool ccm;

        if (!mazzo_p.empty()) {
            if (first == 1) {
                auto [c31, c32] = give_the_cards_winner_trick_n1(mazzo_p, m, cipdg1, cipdg2);
                print("le tue carte sono(Andrew):   ");
                print_mazzo(c31);
                cout << endl << endl;

                delay(500);

                while (condition_n1) {
                    ncp1 = pick_card();
                    if (!v_p(c31, ncp1)) {
                        card_shot1 = ncp1;
                        condition_n1 = false;
                    } else {
                        print("tiri carte che non hai!!!     riprova");
                    }
                }
                print("le tue carte sono(Geppetto):   ");
                print_mazzo(c32);
                cout << endl << endl;

                delay(500);

                while (condition_n2) {
                    ncp2 = pick_card();
                    if (!v_p(c32, ncp2)) {
                        card_shot2 = ncp2;
                        condition_n2 = false;
                    } else {
                        print("tiri carte che non hai!!!     riprova");
                    }
                }

                cipdg1.erase(remove(cipdg1.begin(), cipdg1.end(), card_shot1), cipdg1.end());
                cipdg2.erase(remove(cipdg2.begin(), cipdg2.end(), card_shot2), cipdg2.end());

                ccm = won_the_trick_shooter_n1(card_shot1, card_shot2, briscola);
                give_the_cards_winner(ccm, loot1, loot2, card_shot1, card_shot2);

                delay(500);

                print_win_trick_name(ccm);
            } else if (first == 2) {
                auto [c31, c32] = give_the_cards_winner_trick_n2(mazzo_p, m, cipdg1, cipdg2);
                print("le tue carte sono(Geppetto):   ");
                print_mazzo(c32);
                cout << endl << endl;

                delay(500);

                while (condition_n2) {
                    ncp2 = pick_card();
                    if (!v_p(c32, ncp2)) {
                        card_shot2 = ncp2;
                        condition_n2 = false;
                    } else {
                        print("tiri carte che non hai!!!     riprova");
                    }
                }
                print("le tue carte sono(Andrew):   ");
                print_mazzo(c31);
                cout << endl << endl;

                delay(500);

                while (condition_n1) {
                    ncp1 = pick_card();
                    if (!v_p(c31, ncp1)) {
                        card_shot1 = ncp1;
                        condition_n1 = false;
                    } else {
                        print("tiri carte che non hai!!!     riprova");
                    }
                }

                cipdg1.erase(remove(cipdg1.begin(), cipdg1.end(), card_shot1), cipdg1.end());
                cipdg2.erase(remove(cipdg2.begin(), cipdg2.end(), card_shot2), cipdg2.end());

                ccm = won_the_trick_shooter_n2(card_shot1, card_shot2, briscola);
                give_the_cards_winner(ccm, loot1, loot2, card_shot1, card_shot2);

                delay(500);
                
                print_win_trick_name(ccm);

            }
        } else {
            if (first == 1) {
                print("le tue carte sono(Andrew):   ");
                print_mazzo(cipdg1);
                cout << endl << endl;

                delay(500);

                while (condition_n1) {
                    ncp1 = pick_card();
                    if (!v_p(cipdg1, ncp1)) {
                        card_shot1 = ncp1;
                        condition_n1 = false;
                    } else {
                        print("tiri carte che non hai!!!     riprova");
                    }
                }
                print("le tue carte sono(Geppetto):   ");
                print_mazzo(cipdg2);
                cout << endl << endl;

                delay(500);

                while (condition_n2) {
                    ncp2 = pick_card();
                    if (!v_p(cipdg2, ncp2)) {
                        card_shot2 = ncp2;
                        condition_n2 = false;
                    } else {
                        print("tiri carte che non hai!!!     riprova");
                    }
                }

                cipdg1.erase(remove(cipdg1.begin(), cipdg1.end(), card_shot1), cipdg1.end());
                cipdg2.erase(remove(cipdg2.begin(), cipdg2.end(), card_shot2), cipdg2.end());

                ccm = won_the_trick_shooter_n1(card_shot1, card_shot2, briscola);
                give_the_cards_winner(ccm, loot1, loot2, card_shot1, card_shot2);

                delay(500);

                print_win_trick_name(ccm);
            } else if (first == 2) {
                print("le tue carte sono(Geppetto):   ");
                print_mazzo(cipdg2);
                cout << endl << endl;

                delay(500);

                while (condition_n2) {
                    ncp2 = pick_card();
                    if (!v_p(cipdg2, ncp2)) {
                        card_shot2 = ncp2;
                        condition_n2 = false;
                    } else {
                        print("tiri carte che non hai!!!     riprova");
                    }
                }
                print("le tue carte sono(Andrew):   ");
                print_mazzo(cipdg1);
                cout << endl << endl;

                delay(500);

                while (condition_n1) {
                    ncp1 = pick_card();
                    if (!v_p(cipdg1, ncp1)) {
                        card_shot1 = ncp1;
                        condition_n1 = false;
                    } else {
                        print("tiri carte che non hai!!!     riprova");
                    }
                }

                cipdg1.erase(remove(cipdg1.begin(), cipdg1.end(), card_shot1), cipdg1.end());
                cipdg2.erase(remove(cipdg2.begin(), cipdg2.end(), card_shot2), cipdg2.end());

                ccm = won_the_trick_shooter_n2(card_shot1, card_shot2, briscola);
                give_the_cards_winner(ccm, loot1, loot2, card_shot1, card_shot2);

                delay(500);
                
                print_win_trick_name(ccm);

            }
        }

        return ccm;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    void delay(int time) {
        this_thread::sleep_for(chrono::milliseconds(time));
    }



};

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

class AI : public game {
    private:

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    vector<int> card_dont_esc;
    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    int MAX(vector<int> vettore) {
        int MMM = 0;
        int i = 0;
        int VVRR;
        while (i < vettore.size()) {
            if (vettore[i] > MMM) {
                MMM = vettore[i];
                VVRR = i;
            }
            i++;
        }

        return VVRR;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    int MIN(vector<int> vettore) {
        int MMM = vettore[0];
        int i = 0;
        int VVRR;
        while (i < vettore.size()) {
            if (vettore[i] < MMM) {
                MMM = vettore[i];
                VVRR = i;
            }
            i++;
        }

        return VVRR;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    public:
    vector<int> logCards(const vector<int> carte, vector<int>& card_esc) {
        for (int c : carte) {
            if (v_p(card_esc, c)) {
                card_esc.push_back(c);
            }
        }

        return card_esc;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    bool isCardRemaining(int carta, vector<int>& card_esc) {
        return v_p(card_esc, carta);
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    vector<int> CardPPEsc(vector<int>& card_esc) {
        card_dont_esc.clear();
        for (int i = 1; i < 41; i++) {
            if (isCardRemaining(i, card_esc)) {
                card_dont_esc.push_back(i);
            }
        }

        return card_dont_esc;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    public:

    int Response(vector<int> AI_cards, int cardshooted, int briscola) {
        vector<int> goodshot;
        vector<int> badshot;
        for (int i = 0; i < 3; i++) {
            if (cardType(cardshooted) == cardType(AI_cards[i])) {
                if (cardValue(cardshooted) > cardValue(AI_cards[i])) {
                    badshot.push_back(AI_cards[i]);
                } else if (cardValue(cardshooted) < cardValue(AI_cards[i])) {
                    goodshot.push_back(AI_cards[i]);
                }
            } else if (cardType(cardshooted) != cardType(AI_cards[i])) {
                if (cardType(cardshooted) == briscola) {
                    badshot.push_back(AI_cards[i]);
                } else if (cardType(AI_cards[i]) == briscola) {
                    goodshot.push_back(AI_cards[i]);
                }
            }
        }

        vector<int> badpoints;
        vector<int> badpoints_i;
        vector<int> b_badpoints;
        vector<int> b_badpoints_i;
        vector<int> b_goodpoints;
        vector<int> b_goodpoints_i;
        vector<int> goodpoints;
        vector<int> goodpoints_i;
        vector<int> dont_to_shot;
        vector<int> possible_shot;
        int AI_shot;

        if (goodshot.empty()) {
            for (int i = 0; i < badshot.size(); i++) {
                if (cardType(badshot[i]) == briscola) {
                    if (cardPoints(badshot[i]) < 3) {
                        b_badpoints.push_back(cardPoints(badshot[i]) + cardPoints(cardshooted));
                        badpoints_i.push_back(badshot[i]);
                    } else {
                        dont_to_shot.push_back(badshot[i]);
                    }
                } else {
                    badpoints.push_back(cardPoints(badshot[i]) + cardPoints(cardshooted));
                    badpoints_i.push_back(badshot[i]);
                }
            }
        } else if (!goodshot.empty()) {
            for (int i = 0; i < goodshot.size(); i++) {
                if (cardType(goodshot[i]) == briscola) {
                    if (cardPoints(goodshot[i]) == 0) {
                        b_goodpoints.push_back(cardPoints(cardshooted));
                        b_goodpoints_i.push_back(goodshot[i]);
                    } else if (cardPoints(goodshot[i]) == 2) {
                        b_goodpoints.push_back(2 + cardPoints(cardshooted));
                        b_goodpoints_i.push_back(goodshot[i]);
                    } else if (cardPoints(goodshot[i]) == 3) {
                        b_goodpoints.push_back(3 + cardPoints(cardshooted));
                        b_goodpoints_i.push_back(goodshot[i]);
                    } else if (cardPoints(goodshot[i]) == 4) {
                        if (cardPoints(cardshooted) < 2) {
                            dont_to_shot.push_back(goodshot[i]);
                        } else {
                            b_goodpoints.push_back(4 + cardPoints(cardshooted));
                            b_goodpoints_i.push_back(goodshot[i]);
                        }
                    } else if (cardPoints(goodshot[i]) == 10) {
                        if (cardPoints(cardshooted) < 4) {
                            dont_to_shot.push_back(goodshot[i]);
                        } else {
                            b_goodpoints.push_back(10 + cardPoints(cardshooted));
                            b_goodpoints_i.push_back(goodshot[i]);
                        }
                    } else if (cardPoints(goodshot[i]) == 11) {
                        if (cardPoints(cardshooted) < 4) {
                            dont_to_shot.push_back(goodshot[i]);
                        } else {
                            b_goodpoints.push_back(11 + cardPoints(cardshooted));
                            b_goodpoints_i.push_back(goodshot[i]);
                        }
                    }
                } else if (cardType(goodshot[i]) != briscola) {
                    goodpoints.push_back(cardPoints(goodshot[i]) + cardPoints(cardshooted));
                    goodpoints_i.push_back(goodshot[i]);
                }
            }
        }

        if (!goodpoints.empty()) {
            possible_shot.push_back(goodpoints_i[MAX(goodpoints)]);
        } else if (goodpoints.empty()) {
            if (!badpoints.empty()) {
                possible_shot.push_back(badpoints_i[MIN(badpoints)]);
            }
            if (!b_goodpoints.empty()) {
                possible_shot.push_back(b_goodpoints_i[MIN(b_goodpoints)]);
            }
            if (!b_badpoints.empty() && b_goodpoints.empty() && badpoints.empty()) {
                possible_shot.push_back(b_badpoints_i[MIN(b_badpoints)]);
            }
        }

        if (goodpoints.empty() && b_goodpoints.empty() && badpoints.empty() && b_badpoints.empty() && !dont_to_shot.empty()) {
            vector<int> badbadpoints;
            for (int i = 0; i < dont_to_shot.size(); i++) {
                badbadpoints.push_back(cardPoints(dont_to_shot[i]));
            }
            possible_shot.push_back(dont_to_shot[MIN(badbadpoints)]);
        }

        if (possible_shot.size() == 1) {
            return possible_shot[0];
        } else if (possible_shot.size() == 2) {
            if (!badpoints.empty() && !b_goodpoints.empty()) {
                if (cardPoints(possible_shot[0]) == 0 && cardPoints(possible_shot[1]) == 0) {
                    return possible_shot[0];
                } else if (cardPoints(possible_shot[0]) > cardPoints(possible_shot[1]) || cardPoints(possible_shot[0]) < cardPoints(possible_shot[1])) {
                    return possible_shot[1];
                }
            }
            
        }

        return AI_cards[0];


    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    vector<int> memory(int n, vector<int> arr) {
        if (v_p(arr, n)) {
            arr.push_back(n);
        }

        return arr;
    }

    vector<int> total_memory(vector<int> arr) {
        vector<int> n;
        for (int nummero : arr) {
            if (v_p(arr, nummero)) {
            n.push_back(nummero);
            }
        }

        return n;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    vector<int> success_probability(vector<int>& MAZZO, vector<int> AI_MYC, vector<int>& card_esc, int briscola) {
        vector<int> tmp = logCards(MAZZO, card_esc);
        vector<int> esc = CardPPEsc(tmp);
        vector<int> prVt;


        for (int i = 0; i < AI_MYC.size(); i++) {
            memory(AI_MYC[i], card_esc);
        }

        esc = CardPPEsc(card_esc);

        for (int i = 0; i < 3; i++) {
            int PP1;
            for (int j = 0; j < esc.size(); j++) {
                int counter1 = 0;
                if (won_the_trick_shooter_n2(esc[j], AI_MYC[i], briscola)) {
                    counter1++;
                }
                PP1 = esc.empty() ? 0 : static_cast<int>((static_cast<float>(counter1) / esc.size()) * 100);

            }
            prVt.push_back(PP1);
        }

        return prVt;


    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    pair<vector<float>, vector<float>> badAndgood_points_m(vector<int>& MAZZO, vector<int> AI_MYC, vector<int>& card_esc, int briscola) {
        vector<int> tmp = logCards(MAZZO, card_esc);
        vector<int> esc = CardPPEsc(tmp);
        vector<int> t_bad_points_vector;
        vector<int> t_good_points_vector;
        vector<float> m_bad_points;
        vector<float> m_good_points;

        for (int i = 0; i < 3; i++) {
            int BP1;
            for (int j = 0; j < esc.size(); j++) {
                int counter1 = 0;
                if (!won_the_trick_shooter_n2(esc[j], AI_MYC[i], briscola)) {
                    BP1 += cardPoints(AI_MYC[i]) + cardPoints(esc[j]);
                }
                
            }

            t_bad_points_vector.push_back(BP1);
    
            
        }

        for (int i = 0; i < 3; i++) {
            int BP1;
            for (int j = 0; j < esc.size(); j++) {
                int counter1 = 0;
                if (won_the_trick_shooter_n2(esc[j], AI_MYC[i], briscola)) {
                    BP1 += cardPoints(AI_MYC[i]) + cardPoints(esc[j]);
                }
                
            }
            t_good_points_vector.push_back(BP1);
        }

        for (int i = 0; i < 3; i++) {
            float N_float = esc.empty() ? 0 : static_cast<float>(t_bad_points_vector[i]) / esc.size();
            m_bad_points.push_back(N_float);
        }

        for (int i = 0; i < 3; i++) {
            float N_float = esc.empty() ? 0 : static_cast<float>(t_good_points_vector[i]) / esc.size();
            m_good_points.push_back(N_float);
        }

        return {m_bad_points, m_good_points};

    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


    int initiative(vector<int> Mazzo, vector<int> AI_cards, vector<int>& card_esc, int briscola) {
        auto [bad_slide, good_slide] = badAndgood_points_m(Mazzo, AI_cards, card_esc, briscola);
        vector<int> good_initiative;
        vector<int> b_good_initiative;
        vector<int> bad_initiative;
        vector<int> b_bad_initiative;
        vector<int> good_initiative_i;
        vector<int> b_good_initiative_i;
        vector<int> bad_initiative_i;
        vector<int> b_bad_initiative_i;
        vector<int> possible;
        vector<int> possible_i;
        vector<int> balance;
        int bestinitiative = 0;
        int best_initiative_i;
        int worstinitiative;

        for (int i = 0; i < AI_cards.size(); i++) {
            if (bad_slide[i] > good_slide[i]) {
                if (cardType(AI_cards[i]) == briscola) {
                    b_bad_initiative.push_back(AI_cards[i]);
                    b_bad_initiative_i.push_back(i);
                } else if (cardType(AI_cards[i]) != briscola) {
                    bad_initiative.push_back(AI_cards[i]);
                    bad_initiative_i.push_back(i);
                }
            } else if (good_slide[i] > bad_slide[i]) {
                if (cardType(AI_cards[i]) == briscola) {
                    switch (cardPoints(AI_cards[i])) {
                        case 2:
                            if (good_slide[i] >= 5 && success_probability(Mazzo, AI_cards, card_esc, briscola)[i] > 50) {
                                b_good_initiative.push_back(AI_cards[i]);
                            } else {
                                b_bad_initiative.push_back(AI_cards[i]);
                                b_bad_initiative_i.push_back(i);
                            }
                            break;
                        case 3:
                            if (good_slide[i] >= 5.5 && success_probability(Mazzo, AI_cards, card_esc, briscola)[i] > 55) {
                                b_good_initiative.push_back(AI_cards[i]);
                            } else {
                                b_bad_initiative.push_back(AI_cards[i]);
                                b_bad_initiative_i.push_back(i);
                            }
                            break;
                        case 4:
                            if (good_slide[i] >= 6.5 && success_probability(Mazzo, AI_cards, card_esc, briscola)[i] > 70) {
                                b_good_initiative.push_back(AI_cards[i]);
                            } else {
                                b_bad_initiative.push_back(AI_cards[i]);
                                b_bad_initiative_i.push_back(i);
                            }
                            break;
                        case 10:
                            if (good_slide[i] >= 18 && success_probability(Mazzo, AI_cards, card_esc, briscola)[i] > 98) {
                                b_good_initiative.push_back(AI_cards[i]);
                            } else {
                                b_bad_initiative.push_back(AI_cards[i]);
                                b_bad_initiative_i.push_back(i);
                            }
                            break;
                        case 11:
                            if (good_slide[i] >= 19) {
                                b_good_initiative.push_back(AI_cards[i]);
                            } else {
                                b_bad_initiative.push_back(AI_cards[i]);
                                b_bad_initiative_i.push_back(i);
                            }
                            break;
                        default:
                            if (good_slide[i] >= 3 && success_probability(Mazzo, AI_cards, card_esc, briscola)[i] > 40) {
                                b_good_initiative.push_back(AI_cards[i]);
                            } else {
                                b_bad_initiative.push_back(AI_cards[i]);
                                b_bad_initiative_i.push_back(i);
                            }
                        break;
                    }
                } else if (cardType(AI_cards[i]) != briscola) {
                    switch (cardPoints(AI_cards[i])) {
                        case 2:
                            if (good_slide[i] >= 3 && success_probability(Mazzo, AI_cards, card_esc, briscola)[i] > 50) {
                                good_initiative.push_back(AI_cards[i]);
                            } else {
                                bad_initiative.push_back(AI_cards[i]);
                                bad_initiative_i.push_back(i);
                            }
                            break;
                        case 3:
                            if (good_slide[i] >= 4 && success_probability(Mazzo, AI_cards, card_esc, briscola)[i] > 55) {
                                good_initiative.push_back(AI_cards[i]);
                            } else {
                                bad_initiative.push_back(AI_cards[i]);
                                bad_initiative_i.push_back(i);
                            }
                            break;
                        case 4:
                            if (good_slide[i] >= 5 && success_probability(Mazzo, AI_cards, card_esc, briscola)[i] > 57) {
                                good_initiative.push_back(AI_cards[i]);
                            } else {
                                bad_initiative.push_back(AI_cards[i]);
                                bad_initiative_i.push_back(i);
                            }
                            break;
                        case 10:
                            if (good_slide[i] >= 8 && success_probability(Mazzo, AI_cards, card_esc, briscola)[i] > 80) {
                                good_initiative.push_back(AI_cards[i]);
                            } else {
                                bad_initiative.push_back(AI_cards[i]);
                                bad_initiative_i.push_back(i);
                            }
                            break;
                        case 11:
                            if (good_slide[i] >= 9 && success_probability(Mazzo, AI_cards, card_esc, briscola)[i] > 95) {
                                good_initiative.push_back(AI_cards[i]);
                            } else {
                                bad_initiative.push_back(AI_cards[i]);
                                bad_initiative_i.push_back(i);
                            }
                            break;
                        default:
                            if (good_slide[i] >= 0 && success_probability(Mazzo, AI_cards, card_esc, briscola)[i] > 30 && bad_slide[i] <= 6) {
                                good_initiative.push_back(AI_cards[i]);
                            } else {
                                bad_initiative.push_back(AI_cards[i]);
                                bad_initiative_i.push_back(i);
                            }
                        break;
                    }
                }
            }
        }

        if (good_initiative.empty()) {
            if (!b_good_initiative.empty()) {
                for (int INTERO : b_good_initiative_i) {
                    possible_i.push_back(INTERO);
                }
                for (int INTERO : b_good_initiative) {
                    possible.push_back(INTERO);
                }
            }
            if (!bad_initiative.empty()) {
                for (int INTERO : bad_initiative_i) {
                    possible_i.push_back(INTERO);
                }
                for (int INTERO : bad_initiative) {
                    possible.push_back(INTERO);
                }
            }
        } else if (!good_initiative.empty()) {
            for (int INTERO : good_initiative_i) {
                possible_i.push_back(INTERO);
            }
            for (int INTERO : good_initiative) {
                possible.push_back(INTERO);
            }
        }

        for (int i = 0; i < 3; i++) {
            balance.push_back(good_slide[i] - bad_slide[i]);
        }

        int FDI;

        for (int i = 0; i < possible.size(); i++) {
            if (balance[possible_i[i]] > bestinitiative) {
                bestinitiative = balance[possible_i[i]];
                FDI = i;
            }

        }

        return AI_cards[FDI];

    }

    void print_win_trick_name_AI(bool winner) {
        if(winner) {
            print("l'AI ha vinto la mano");
        } else if (!winner) {
            print("tu hai vinto la mano");
        }

        cout << endl;
    }

    bool name_the_winner_AI(vector<int> mazzo, vector<int> loot1, vector<int> loot2) {

        if (!mazzo.empty()) {
            return false;
        }

        int PP1 = totalPoints(loot1);
        int PP2 = totalPoints(loot2);

        if (PP1 > PP2) {
            cout << "l'AI ha vinto la partita";
            return true;
            
        } else if (PP2 > PP1) {
            cout << "hai vinto la partita";
            return true;
            
        } else if (PP2 == PP1) {
            cout << "patta";
            return true;
            
        }

        return false;
    }

    bool game(vector<int>& mazzo_p, vector<int>& loot1, vector<int>& loot2, int first, const int briscola, int m, vector<int>& cipdg1, vector<int>& cipdg2, vector<int>& card_esc) {
    
        int ncp2;
        int AI_card_shooted;
        int card_shot2;
        bool valid_input = false;
        bool ccm;

        
        if (!mazzo_p.empty()) {
            if (first == 1) {
                auto [c31, c32] = give_the_cards_winner_trick_n1(mazzo_p, m, cipdg1, cipdg2);
                delay(500);

                AI_card_shooted = initiative(mazzo_p, c31, card_esc, briscola);

                print("L'AI tira: ");
                print_card(AI_card_shooted);
                cout << endl << endl;

                print("Le tue carte (Geppetto):");
                print_mazzo(c32);
                cout << endl;

                delay(500);

                while (!valid_input) {
                    ncp2 = pick_card();
                    if (!v_p(c32, ncp2)) {
                        card_shot2 = ncp2;
                        valid_input = true;
                    } else {
                        print("Tiri carte che non hai! Riprova.");
                    }
                }

                cipdg1.erase(std::remove(cipdg1.begin(), cipdg1.end(), AI_card_shooted), cipdg1.end());
                cipdg2.erase(std::remove(cipdg2.begin(), cipdg2.end(), card_shot2), cipdg2.end());

                ccm = won_the_trick_shooter_n1(AI_card_shooted, card_shot2, briscola);
                give_the_cards_winner(ccm, loot1, loot2, AI_card_shooted, card_shot2);

                delay(500);
                print_win_trick_name_AI(ccm);

            } else if (first == 2) {
                auto [c31, c32] = give_the_cards_winner_trick_n2(mazzo_p, m, cipdg1, cipdg2);

                print("Le tue carte (Geppetto):");
                print_mazzo(c32);
                cout << endl;

                delay(500);

                while (!valid_input) {
                    ncp2 = pick_card();
                    if (!v_p(c32, ncp2)) {
                        card_shot2 = ncp2;
                        valid_input = true;
                    } else {
                        print("Tiri carte che non hai! Riprova.");
                    }
                }

                AI_card_shooted = Response(c31, card_shot2, briscola);
                print("L'AI tira: ");
                print_card(AI_card_shooted);
                cout << endl;

                cipdg1.erase(std::remove(cipdg1.begin(), cipdg1.end(), AI_card_shooted), cipdg1.end());
                cipdg2.erase(std::remove(cipdg2.begin(), cipdg2.end(), card_shot2), cipdg2.end());

                ccm = won_the_trick_shooter_n2(AI_card_shooted, card_shot2, briscola);
                give_the_cards_winner(ccm, loot1, loot2, AI_card_shooted, card_shot2);

                delay(500);
                print_win_trick_name_AI(ccm);
            }

        } else {
            
            if (first == 1) {
                delay(500);

                AI_card_shooted = initiative(mazzo_p, cipdg1, card_esc, briscola);

                print("L'AI tira:");
                print_card(AI_card_shooted);
                cout << endl;

                print("Le tue carte (Geppetto):");
                print_mazzo(cipdg2);
                cout << endl;

                delay(500);

                while (!valid_input) {
                    ncp2 = pick_card();
                    if (!v_p(cipdg2, ncp2)) {
                        card_shot2 = ncp2;
                        valid_input = true;
                    } else {
                        print("Tiri carte che non hai! Riprova.");
                    }
                }

                cipdg1.erase(std::remove(cipdg1.begin(), cipdg1.end(), AI_card_shooted), cipdg1.end());
                cipdg2.erase(std::remove(cipdg2.begin(), cipdg2.end(), card_shot2), cipdg2.end());

                ccm = won_the_trick_shooter_n1(AI_card_shooted, card_shot2, briscola);
                give_the_cards_winner(ccm, loot1, loot2, AI_card_shooted, card_shot2);

                delay(500);
                print_win_trick_name_AI(ccm);

            } else if (first == 2) {
                print("Le tue carte (Geppetto):");
                print_mazzo(cipdg2);
                cout << endl;

                delay(500);

                while (!valid_input) {
                    ncp2 = pick_card();
                    if (!v_p(cipdg2, ncp2)) {
                        card_shot2 = ncp2;
                        valid_input = true;
                    } else {
                        print("Tiri carte che non hai! Riprova.");
                    }
                }

                AI_card_shooted = Response(cipdg1, card_shot2, briscola);
                print("L'AI tira:");
                print_card(AI_card_shooted);
                cout << endl;

                cipdg1.erase(std::remove(cipdg1.begin(), cipdg1.end(), AI_card_shooted), cipdg1.end());
                cipdg2.erase(std::remove(cipdg2.begin(), cipdg2.end(), card_shot2), cipdg2.end());

                ccm = won_the_trick_shooter_n2(AI_card_shooted, card_shot2, briscola);
                give_the_cards_winner(ccm, loot1, loot2, AI_card_shooted, card_shot2);

                delay(500);
                print_win_trick_name_AI(ccm);
            }
        }

        return ccm;
    }

    bool condition(vector<int> MMazzo, vector<int> cg1, vector<int> cg2) {
        if (!MMazzo.empty()) {
            return true;
        } else {
            if (!cg1.empty()) {
                return true;
            } else if (!cg2.empty()) {
                return true;
            }
        }

        return false;
    }





};

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

int main() {
    card mazziere;
    game gioco_regole;
    AI nonno_Brescia;

    string carattere;

    do {
        cout << "\nModalità di gioco (PVP / PVAI) oppure digita 'ESCI' per uscire: ";
        cin >> carattere;
        transform(carattere.begin(), carattere.end(), carattere.begin(), ::toupper);

        if (carattere == "PVP") {

            vector<int> MMazzo = mazziere.mischia();
            const int briscola = gioco_regole.Trump(MMazzo);
            cout << endl << endl;

            vector<int> loot1;
            vector<int> loot2;
            vector<int> carte_del_giocatore1;
            vector<int> carte_del_giocatore2;

            int turno = gioco_regole.random_n(1, 2);
            int j = 1;
            bool CCCC;

            while (nonno_Brescia.condition(MMazzo, carte_del_giocatore1, carte_del_giocatore2)) {

                cout << "\n------ MANO " << j << " ------\n";
                CCCC = gioco_regole.dinamic(MMazzo, loot1, loot2, turno, briscola, j, carte_del_giocatore1, carte_del_giocatore2);
                turno = (CCCC) ? 1 : 2;

                j++;

                gioco_regole.delay(1500);
            }

            gioco_regole.name_the_winner(MMazzo, loot1, loot2);

            cout << "\nPunti giocatore 1: " << mazziere.totalPoints(loot1);
            cout << "\nPunti giocatore 2: " << mazziere.totalPoints(loot2) << endl;
        }

        else if (carattere == "PVAI") {

            vector<int> MMazzo = mazziere.mischia();
            const int briscola = gioco_regole.Trump(MMazzo);
            cout << endl << endl;

            vector<int> loot1;
            vector<int> loot2;
            vector<int> carte_del_giocatore1;
            vector<int> carte_del_giocatore2;

            int turno = gioco_regole.random_n(1, 2);
            int j = 1;
            bool CCCC;

            while (nonno_Brescia.condition(MMazzo, carte_del_giocatore1, carte_del_giocatore2)) {

                cout << "\n------ MANO " << j << " ------\n";

                vector<int> esc = nonno_Brescia.total_memory(MMazzo);
                CCCC = nonno_Brescia.game(MMazzo, loot1, loot2, turno, briscola, j, carte_del_giocatore1, carte_del_giocatore2, esc);

                turno = (CCCC) ? 1 : 2;
                j++;
                gioco_regole.delay(1500);
            }

            nonno_Brescia.name_the_winner_AI(MMazzo, loot1, loot2);

            cout << "\nPunti AI: " << mazziere.totalPoints(loot1);
            cout << "\nPunti Giocatore: " << mazziere.totalPoints(loot2) << endl;
        }

    } while (carattere == "PVP" || carattere == "PVAI");

    cout << "\nGrazie per aver giocato! A presto. 🃏" << endl;
    return 0;
}
//--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
