#include <iostream>
#include <fstream>
#include <string>
using namespace std;
string catName[4] = {"Countries", "Animals", "Movies", "Sports"};
string levelName[3] = {"Easy", "Medium", "Hard"};
string lower(string s) {
    for (int i = 0; i < s.size(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] + 32;
    return s;
}
string clean(string s) {
    s = lower(s);
    string r = "";
    for (int i = 0; i < s.size(); i++)
        if ((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= '0' && s[i] <= '9')) r += s[i];
    return r;
}
string ask(string msg) {
    cout << msg;
    string s;
    getline(cin, s);
    return s;
}
int toInt(string s) {  
    if (s.size() == 0 || s.size() > 8) return -1;
    int n = 0;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return -1;
        n = n * 10 + (s[i] - '0');
    }
    return n;
}
int askInt(string msg, int lo, int hi) {
    while (true) {
        string s = ask(msg);
        if (!cin) return hi;  // input ended
        int n = toInt(s);
        if (n >= lo && n <= hi) return n;
        cout << "  Enter a number from " << lo << " to " << hi << "\n";
    }
}
struct Question {
    int cat, level; 
    string answer;
    string clue[5];
    Question* next;
};
Question* qHead = 0;  
Question* newQuestion(int cat, int level, string ans, string c1, string c2, string c3, string c4, string c5) {
    Question* q = new Question;
    q->cat = cat;
    q->level = level;
    q->answer = ans;
    q->clue[0] = c1;
    q->clue[1] = c2;
    q->clue[2] = c3;
    q->clue[3] = c4;
    q->clue[4] = c5;
    q->next = 0;
    return q;
}
void addQ(int cat, int level, string ans, string c1, string c2, string c3, string c4, string c5) {
    Question* q = newQuestion(cat, level, ans, c1, c2, c3, c4, c5);
    if (qHead == 0) {
        qHead = q;
        return;
    }
    Question* t = qHead;
    while (t->next != 0) t = t->next;
    t->next = q;
}
bool deleteQ(string ans) {
    Question *prev = 0, *cur = qHead;
    while (cur != 0 && clean(cur->answer) != clean(ans)) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == 0) return false;
    if (prev == 0) qHead = cur->next;
    else prev->next = cur->next;
    delete cur;
    return true;
}
void showQuestions(string key) {  
    int found = 0;
    for (Question* q = qHead; q != 0; q = q->next) {
        if (key != "" && lower(q->answer).find(lower(key)) == string::npos) continue;
        cout << "  " << q->answer << "  [" << catName[q->cat] << ", " << levelName[q->level - 1] << "]\n";
        found++;
    }
    cout << "  " << found << " question(s)\n";
}
void loadQuestions() {
    addQ(0, 1, "Japan", "I am an island nation in East Asia.", "My capital is Tokyo.", "I am called the Land of the Rising Sun.", "Mount Fuji is my highest peak.", "Sushi and anime come from me.");
    addQ(0, 1, "Egypt", "I am in north-east Africa.", "The Nile flows through me.", "My capital is Cairo.", "I have pyramids at Giza.", "Pharaohs once ruled me.");
    addQ(0, 2, "Brazil", "I am the largest country in South America.", "My language is Portuguese.", "The Amazon rainforest covers me.", "My capital is Brasilia.", "I have won the World Cup five times.");
    addQ(0, 2, "Turkey", "I am in two continents.", "My biggest city is Istanbul.", "My capital is Ankara.", "The Bosphorus strait runs through me.", "I am famous for kebabs and Turkish delight.");
    addQ(0, 3, "Bhutan", "I am a landlocked country in South Asia.", "I lie in the Himalayas.", "I measure Gross National Happiness.", "My capital is Thimphu.", "Tiger's Nest monastery is in me.");
    addQ(0, 3, "Kazakhstan", "I am the largest landlocked country.", "I was part of the Soviet Union.", "I border Russia and China.", "My capital is Astana.", "Baikonur Cosmodrome is in me.");

    addQ(1, 1, "Elephant", "I am the largest land animal.", "I have big ears and grey skin.", "I have ivory tusks.", "I use my trunk to drink.", "I live in herds in Africa and Asia.");
    addQ(1, 1, "Penguin", "I am a bird that cannot fly.", "I live in cold places.", "I am a great swimmer.", "I look like I wear a tuxedo.", "The Emperor is my biggest kind.");
    addQ(1, 2, "Chameleon", "I am a reptile.", "My eyes move independently.", "I have a long sticky tongue.", "I change my colour.", "Madagascar has many of my kind.");
    addQ(1, 2, "Octopus", "I live in the ocean.", "I have no bones.", "I have three hearts.", "I squirt ink to escape.", "I have eight arms.");
    addQ(1, 3, "Axolotl", "I am an amphibian from Mexico.", "I live in lakes near Mexico City.", "I keep my gills all my life.", "I can regrow lost limbs.", "I am called the Mexican walking fish.");
    addQ(1, 3, "Pangolin", "I am a mammal with scales.", "I eat ants and termites.", "I roll into a ball when scared.", "I am the most trafficked mammal.", "My scales are made of keratin.");

    addQ(2, 1, "Titanic", "I am a film from 1997.", "James Cameron directed me.", "I am a love story on a ship.", "Jack and Rose are my heroes.", "An iceberg sinks my ship.");
    addQ(2, 1, "Frozen", "I am a Disney animated film.", "I have two sisters, Elsa and Anna.", "A snowman called Olaf is in me.", "I am set in Arendelle.", "I have the song Let It Go.");
    addQ(2, 2, "Inception", "I am a sci-fi film from 2010.", "Christopher Nolan directed me.", "Leonardo DiCaprio stars in me.", "My story is inside dreams.", "A spinning top ends me.");
    addQ(2, 2, "Jurassic Park", "I am a film from 1993.", "Steven Spielberg directed me.", "I am based on a Michael Crichton novel.", "I have a park of cloned animals.", "A T. rex escapes in the rain.");
    addQ(2, 3, "Parasite", "I am a South Korean film.", "Bong Joon-ho directed me.", "I am about class inequality.", "A rich and a poor family are my centre.", "I was the first non-English Best Picture winner.");
    addQ(2, 3, "Gladiator", "I am a film from 2000.", "Ridley Scott directed me.", "Russell Crowe stars in me.", "I am set in ancient Rome.", "Are you not entertained?");

    addQ(3, 1, "Cricket", "I use a bat and a ball.", "Each team has eleven players.", "I have wickets and stumps.", "I have Test, ODI and T20.", "Pakistan and India love me.");
    addQ(3, 1, "Basketball", "I am played with a hoop.", "Five players per team on court.", "You must dribble the ball.", "The NBA is my famous league.", "A slam dunk is my best move.");
    addQ(3, 2, "Tennis", "I use a racket and a ball.", "I am played on grass, clay or hard court.", "Scoring goes love, 15, 30, 40.", "Wimbledon is my famous event.", "Federer and Nadal play me.");
    addQ(3, 2, "Badminton", "I am played with rackets.", "A net divides my court.", "I am very popular in Asia.", "I use a shuttlecock.", "A powerful shot is called a smash.");
    addQ(3, 3, "Fencing", "I am an Olympic combat sport.", "Players wear white suits and masks.", "My weapons are foil, epee and sabre.", "Hits are scored electronically.", "Lunge, parry and riposte are my moves.");
    addQ(3, 3, "Curling", "I am played on ice.", "Heavy stones slide to a target.", "Players sweep the ice with brushes.", "I am a Winter Olympic sport.", "My target is called the house.");
}
struct Hist {
    string player, answer, result;
    int points;
    Hist* next;
};
Hist* history = 0;  
void pushTo(Hist*& st, Hist* h) {
    h->next = st;
    st = h;
}
Hist* popFrom(Hist*& st) {
    Hist* h = st;
    st = h->next;
    return h;
}
void showPrevious() {
    if (history == 0) {
        cout << "  No previous question yet.\n";
        return;
    }
    Hist* temp = 0;
    while (history != 0) {
        Hist* h = popFrom(history);
        pushTo(temp, h);
        cout << "  --- Previous question (view only) ---\n";
        cout << "  Player: " << h->player << "\n  Answer: " << h->answer << "\n  Result: " << h->result
             << " (+" << h->points << " points)\n";
        if (history == 0) {
            cout << "  (oldest question)\n";
            break;
        }
        if (lower(ask("  Type p for older, or Enter to go back: ")) != "p") break;
    }
    while (temp != 0) pushTo(history, popFrom(temp)); 
}
struct QNode {
    string name;
    QNode* next;
};
QNode *qFront = 0, *qRear = 0;
void enqueue(string name) {
    QNode* n = new QNode;
    n->name = name;
    n->next = 0;
    if (qRear == 0) qFront = n;
    else qRear->next = n;
    qRear = n;
}
string dequeue() {
    QNode* n = qFront;
    string name = n->name;
    qFront = n->next;
    if (qFront == 0) qRear = 0;
    delete n;
    return name;
}
bool inLobby(string name) {
    for (QNode* n = qFront; n != 0; n = n->next)
        if (lower(n->name) == lower(name)) return true;
    return false;
}
struct Rec {
    string name;
    int score, games;
};
Rec all[200];  
int allCount = 0;
Rec res[50];  
int resCount = 0;

int findIn(Rec a[], int n, string name) {
    for (int i = 0; i < n; i++)
        if (lower(a[i].name) == lower(name)) return i;
    return -1;
}
void loadAll() {  
    allCount = 0;
    ifstream f("leaderboard.csv");
    string ln;
    while (allCount < 200 && getline(f, ln)) {
        int c1 = ln.find(',');
        int c2 = ln.find(',', c1 + 1);
        if (c1 <= 0 || c2 < 0) continue;
        int score = toInt(ln.substr(c1 + 1, c2 - c1 - 1));
        if (score < 0) continue; 
        all[allCount].name = ln.substr(0, c1);
        all[allCount].score = score;
        all[allCount].games = toInt(ln.substr(c2 + 1));
        allCount++;
    }
}
void saveAll() {  
    ofstream f("leaderboard.csv");
    f << "username,score,games\n";
    for (int i = 0; i < allCount; i++) f << all[i].name << "," << all[i].score << "," << all[i].games << "\n";
}
void bubbleSort(Rec a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j].score < a[j + 1].score) {
                Rec t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
}
void selectionSort(Rec a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int big = i;
        for (int j = i + 1; j < n; j++)
            if (a[j].score > a[big].score) big = j;
        Rec t = a[i];
        a[i] = a[big];
        a[big] = t;
    }
}
void insertionSort(Rec a[], int n) {
    for (int i = 1; i < n; i++) {
        Rec key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].score < key.score) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}
void showRanking(Rec a[], int n, string title) {
    cout << "\n1) Bubble Sort  2) Selection Sort  3) Insertion Sort\n";
    int c = askInt("Choose sorting algorithm: ", 1, 3);
    if (c == 1) bubbleSort(a, n);
    if (c == 2) selectionSort(a, n);
    if (c == 3) insertionSort(a, n);
    string names[3] = {"Bubble Sort", "Selection Sort", "Insertion Sort"};
    cout << "\n===== " << title << " (sorted using " << names[c - 1] << ") =====\n";
    for (int i = 0; i < n; i++) cout << "  " << i + 1 << ". " << a[i].name << " - " << a[i].score << " points\n";
}
struct Node {
    string name;
    int score;
    Node *left, *right;
};
Node* insertBST(Node* r, string name, int score) {
    if (r == 0) {
        Node* n = new Node;
        n->name = name;
        n->score = score;
        n->left = n->right = 0;
        return n;
    }
    if (score < r->score) r->left = insertBST(r->left, name, score);
    else r->right = insertBST(r->right, name, score);  
    return r;
}
int searchBST(Node* r, int score) {  
    if (r == 0) return 0;
    if (score < r->score) return searchBST(r->left, score);
    if (score > r->score) return searchBST(r->right, score);
    cout << "   " << r->name << " (" << r->score << ")\n";
    return 1 + searchBST(r->right, score);
}
void inorder(Node* r) {
    if (r == 0) return;
    inorder(r->left);
    cout << r->name << "(" << r->score << ") ";
    inorder(r->right);
}
void preorder(Node* r) {
    if (r == 0) return;
    cout << r->name << "(" << r->score << ") ";
    preorder(r->left);
    preorder(r->right);
}
void postorder(Node* r) {
    if (r == 0) return;
    postorder(r->left);
    postorder(r->right);
    cout << r->name << "(" << r->score << ") ";
}
void freeBST(Node* r) {
    if (r == 0) return;
    freeBST(r->left);
    freeBST(r->right);
    delete r;
}
void bstMenu(Rec a[], int n) {
    if (n == 0) {
        cout << "  No scores yet.\n";
        return;
    }
    Node* root = 0;
    for (int i = 0; i < n; i++) root = insertBST(root, a[i].name, a[i].score);
    while (true) {
        cout << "\n--- BST Score Analysis ---\n1. Search a score\n2. Highest scorer\n3. Lowest scorer\n"
             << "4. Inorder (sorted)\n5. Preorder\n6. Postorder\n7. Back\n";
        int c = askInt("Choice: ", 1, 7);
        if (c == 7) break;
        if (c == 1) {
            if (searchBST(root, askInt("Score to search: ", 0, 10000000)) == 0) cout << "   not found\n";
        }
        if (c == 2) {
            Node* m = root;
            while (m->right != 0) m = m->right;
            cout << "  Highest score:\n";
            searchBST(root, m->score);
        }
        if (c == 3) {
            Node* m = root;
            while (m->left != 0) m = m->left;
            cout << "  Lowest score:\n";
            searchBST(root, m->score);
        }
        if (c == 4) { cout << "  "; inorder(root); cout << "\n"; }
        if (c == 5) { cout << "  "; preorder(root); cout << "\n"; }
        if (c == 6) { cout << "  "; postorder(root); cout << "\n"; }
    }
    freeBST(root);
}
struct Player {
    string name;
    int score;
    Player* next;
};
Player *turn = 0, *lastP = 0; 
void addPlayer(string name) {
    Player* p = new Player;
    p->name = name;
    p->score = 0;
    if (lastP == 0) {
        p->next = p;
        turn = lastP = p;
    } else {
        p->next = lastP->next;
        lastP->next = p;
        lastP = p;
    }
}
void saveResult(Player* p) {
    res[resCount].name = p->name;
    res[resCount].score = p->score;
    res[resCount].games = 1;
    resCount++;
}
void removeCurrent() {  
    saveResult(turn);
    if (turn->next == turn) {
        delete turn;
        turn = lastP = 0;
        return;
    }
    Player* prev = turn;
    while (prev->next != turn) prev = prev->next;
    prev->next = turn->next;
    if (lastP == turn) lastP = prev;
    Player* dead = turn;
    turn = turn->next;
    delete dead;
}
bool playTurn(Player* p, Question* q, int t, int total) {
    cout << "\n=== Question " << t << "/" << total << " - " << p->name << "'s turn ("
         << levelName[q->level - 1] << ") ===\n";
    cout << "Type your guess, or /hint  /prev  /skip  /quit\n";
    int shown = 1, wrong = 0, points = 0;
    bool quit = false;
    string result = "Skipped";
    while (true) {
        for (int i = 0; i < shown; i++) cout << "Clue " << i + 1 << ": " << q->clue[i] << "\n";
        cout << "(attempts left: " << 3 - wrong << ")\n";
        string g = lower(ask("Your guess: "));
        if (!cin) {  // input ended
            quit = true;
            result = "Left game";
            break;
        }
        if (g == "/hint") {
            if (shown < 5) shown++;
            else cout << "All clues are already shown.\n";
        } else if (g == "/prev") {
            showPrevious();
        } else if (g == "/skip") {
            break;
        } else if (g == "/quit") {
            quit = true;
            result = "Left game";
            break;
        } else if (g != "") {
            if (clean(g) == clean(q->answer)) {
                points = (100 - 15 * (shown - 1) - 10 * wrong) * q->level;
                result = "Correct";
                p->score += points;
                cout << "*** CORRECT! +" << points << " points ***\n";
                break;
            }
            wrong++;
            if (wrong == 3) {
                result = "Wrong";
                break;
            }
            cout << "Wrong, try again.\n";
        }
    }
    if (result != "Correct") cout << "The answer was: " << q->answer << "\n";

    Hist* h = new Hist; 
    h->player = p->name;
    h->answer = q->answer;
    h->result = result;
    h->points = points;
    pushTo(history, h);
    return quit;
}
void playGame() {
    if (qFront == 0) {
        cout << "  Lobby is empty. Register players first.\n";
        return;
    }
    for (int i = 0; i < 4; i++) cout << "  " << i + 1 << ". " << catName[i] << "\n";
    int cat = askInt("Category: ", 1, 4) - 1;
    int level = askInt("Difficulty (1=Easy 2=Medium 3=Hard): ", 1, 3);
    Question *round = 0, *rEnd = 0;
    int rc = 0;
    for (Question* q = qHead; q != 0; q = q->next) {
        if (q->cat != cat || q->level != level) continue;
        Question* c = new Question(*q);
        c->next = 0;
        if (round == 0) round = rEnd = c;
        else rEnd->next = c, rEnd = c;
        rc++;
    }
    if (rc == 0) {
        cout << "  No questions in this category/difficulty.\n";
        return;
    }
    int n = 0;
    while (qFront != 0) {
        addPlayer(dequeue());
        n++;
    }
    int per = askInt("Questions per player (1-5): ", 1, 5);
    int total = per * n;
    if (total > rc) total = rc;
    cout << "Game starts with " << n << " player(s) and " << total << " question(s).\n";
    resCount = 0;
    Question* q = round;
    for (int t = 1; t <= total && turn != 0; t++) {
        bool quit = playTurn(turn, q, t, total);
        q = q->next;
        if (quit) removeCurrent();
        else turn = turn->next;  
    }
    while (turn != 0) removeCurrent();  

    cout << "\n********** GAME OVER **********\n";
    showRanking(res, resCount, "GAME RESULT");

    loadAll(); 
    for (int i = 0; i < resCount; i++) {
        int k = findIn(all, allCount, res[i].name);
        if (k >= 0) {
            all[k].score += res[i].score;
            all[k].games++;
        } else if (allCount < 200) {
            all[allCount] = res[i];
            allCount++;
        }
    }
    saveAll();
    cout << "Scores saved to leaderboard.csv\n";

    if (lower(ask("Show BST analysis of this game? (y/n): ")) == "y") bstMenu(res, resCount);
    while (round != 0) { 
        Question* d = round;
        round = round->next;
        delete d;
    }
    while (history != 0) delete popFrom(history);
}
void registerPlayer() {
    string name = ask("Enter a unique username: ");
    if (name == "" || name.find(',') != string::npos) {
        cout << "  Invalid username.\n";
    } else if (inLobby(name)) {
        cout << "  This username is already in the lobby.\n";
    } else {
        enqueue(name);
        loadAll();
        if (findIn(all, allCount, name) >= 0) cout << "  Welcome back! Your saved score will be updated.\n";
        cout << "  " << name << " joined the lobby.\n";
    }
}
void showLobby() {
    if (qFront == 0) cout << "  Lobby is empty.\n";
    int i = 1;
    for (QNode* n = qFront; n != 0; n = n->next) cout << "  " << i++ << ". " << n->name << "\n";
}
void questionMenu() {
    while (true) {
        cout << "\n--- Questions ---\n1. List all\n2. Add\n3. Delete\n4. Search\n5. Back\n";
        int c = askInt("Choice: ", 1, 5);
        if (c == 5) break;
        if (c == 1) showQuestions("");
        if (c == 2) {
            for (int i = 0; i < 4; i++) cout << "  " << i + 1 << ". " << catName[i] << "\n";
            int cat = askInt("Category: ", 1, 4) - 1;
            int level = askInt("Difficulty (1-3): ", 1, 3);
            string ans = ask("Answer: ");
            string cl[5];
            for (int i = 0; i < 5; i++) cl[i] = ask("Clue " + string(1, '1' + i) + ": ");
            addQ(cat, level, ans, cl[0], cl[1], cl[2], cl[3], cl[4]);
            cout << "  Question added.\n";
        }
        if (c == 3) {
            if (deleteQ(ask("Answer of the question to delete: "))) cout << "  Deleted.\n";
            else cout << "  Not found.\n";
        }
        if (c == 4) showQuestions(ask("Search word: "));
    }
}
int main() {
    loadQuestions();
    cout << "\n##### GUESS WHAT - Clue Based Guessing Game #####\n";
    cout << "Guess from 5 clues. Fewer hints and wrong tries = more points.\n";
    while (true) {
        cout << "\n===== MAIN MENU =====\n1. Register player\n2. View lobby\n3. Start game\n"
             << "4. Manage questions\n5. Leaderboard\n6. Score analysis (BST)\n7. Exit\n";
        int c = askInt("Choice: ", 1, 7);
        if (c == 1) registerPlayer();
        if (c == 2) showLobby();
        if (c == 3) playGame();
        if (c == 4) questionMenu();
        if (c == 5) {
            loadAll();
            if (allCount == 0) cout << "  No saved scores yet.\n";
            else showRanking(all, allCount, "ALL-TIME LEADERBOARD");
        }
        if (c == 6) {
            loadAll();
            bstMenu(all, allCount);
        }
        if (c == 7) {
            cout << "Goodbye!\n";
            return 0;
        }
    }
}
