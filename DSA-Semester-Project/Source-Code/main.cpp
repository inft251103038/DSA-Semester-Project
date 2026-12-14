// DSA Semester Project: Tic Tac Toe
// Muhammad Rehan (INFT251103046)
// Data structures: 2D Array, Stack, Circular Queue, Linked List
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

// 2D ARRAY: the game board
char board[3][3];

// STACK: stores positions of moves, used for Undo
class MoveStack {
    int data[9];
    int top;
public:
    MoveStack() : top(-1) {}
    void push(int pos) { if (top < 8) data[++top] = pos; }
    int pop() { return isEmpty() ? -1 : data[top--]; }
    bool isEmpty() const { return top == -1; }
    int size() const { return top + 1; }
    void clear() { top = -1; }
};

// CIRCULAR QUEUE: decides whose turn it is
class TurnQueue {
    char data[2];
    int front;
public:
    TurnQueue() { reset(); }
    void reset() { data[0] = 'X'; data[1] = 'O'; front = 0; }
    char current() const { return data[front]; }
    // front player goes to the back of the queue
    void rotate() { front = (front + 1) % 2; }
};

// LINKED LIST: history of finished games
struct Node {
    int gameNo;
    string result;
    Node* next;
};

class History {
    Node* head;
    Node* tail;
    int count;
public:
    History() : head(NULL), tail(NULL), count(0) {}
    ~History() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
    void add(const string& result) {
        Node* n = new Node;
        n->gameNo = ++count;
        n->result = result;
        n->next = NULL;
        if (head == NULL) head = tail = n;
        else { tail->next = n; tail = n; }
    }
    void display() const {
        cout << "\n--- Match History ---\n";
        if (head == NULL) cout << "No games played yet.\n";
        for (Node* p = head; p != NULL; p = p->next)
            cout << "Game " << p->gameNo << ": " << p->result << "\n";
    }
};

void resetBoard() {
    for (int i = 0; i < 9; i++) board[i / 3][i % 3] = '1' + i;
}

void showBoard() {
    cout << "\n";
    for (int r = 0; r < 3; r++) {
        cout << " " << board[r][0] << " | " << board[r][1] << " | " << board[r][2] << "\n";
        if (r < 2) cout << "---+---+---\n";
    }
}

bool checkWin(char p) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p) return true;
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p) return true;
    }
    if (board[0][0] == p && board[1][1] == p && board[2][2] == p) return true;
    return board[0][2] == p && board[1][1] == p && board[2][0] == p;
}

// reads one line; exits cleanly if input is closed
string readLine() {
    string s;
    if (!getline(cin, s)) exit(0);
    return s;
}

void playGame(History& history) {
    MoveStack moves;
    TurnQueue turns;
    resetBoard();

    while (true) {
        showBoard();
        char player = turns.current();
        cout << "Player " << player << ", enter 1-9 (U = undo, Q = quit): ";
        string in = readLine();

        if (in == "q" || in == "Q") return;

        if (in == "u" || in == "U") {
            if (moves.isEmpty()) { cout << "Nothing to undo.\n"; continue; }
            int pos = moves.pop();
            board[pos / 3][pos % 3] = '1' + pos;
            turns.rotate();
            cout << "Last move undone.\n";
            continue;
        }

        if (in.length() != 1 || in[0] < '1' || in[0] > '9') {
            cout << "Invalid input! Try again.\n";
            continue;
        }

        int pos = in[0] - '1';
        if (board[pos / 3][pos % 3] != in[0]) {
            cout << "Box already taken! Try again.\n";
            continue;
        }

        board[pos / 3][pos % 3] = player;
        moves.push(pos);

        if (checkWin(player)) {
            showBoard();
            cout << "Player " << player << " WINS!\n";
            history.add(string("Player ") + player + " won");
            return;
        }
        if (moves.size() == 9) {
            showBoard();
            cout << "GAME DRAW!\n";
            history.add("Draw");
            return;
        }
        turns.rotate();
    }
}

int main() {
    History history;
    while (true) {
        cout << "\n===== TIC TAC TOE =====\n";
        cout << "1. New Game\n2. Match History\n3. Exit\nChoice: ";
        string choice = readLine();
        if (choice == "1") playGame(history);
        else if (choice == "2") history.display();
        else if (choice == "3") break;
        else cout << "Invalid choice!\n";
    }
    cout << "Thank you for playing!\n";
    return 0;
}
