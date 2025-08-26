#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <limits>

// Enum to represent piece color - If the color is WHITE then the piece is represented as capital letter else as a small letter 
enum Color { WHITE, BLACK };

// Abstract base class for all pieces
class Piece {
protected:
    Color color;
public:
    Piece(Color c) : color(c) {}
    virtual std::string getName() = 0;
    virtual bool isValidMove(int fromX, int fromY, int toX, int toY,
        const std::vector<std::vector<Piece*>>& board) = 0;
    virtual int getValue() = 0;
    virtual bool isKing() { return false; }
    Color getColor() const { return color; }
    virtual ~Piece() {}
};

class King : public Piece {
public:
    King(Color c) : Piece(c) {}
    std::string getName() override { return color == WHITE ? "K" : "k"; }
    bool isValidMove(int fromX, int fromY, int toX, int toY,
        const std::vector<std::vector<Piece*>>& board) override {
        return (abs(fromX - toX) <= 1 && abs(fromY - toY) <= 1);
    }
    int getValue() override { return 0; }
    bool isKing() override { return true; }
};

class Queen : public Piece {
public:
    Queen(Color c) : Piece(c) {}
    std::string getName() override { return color == WHITE ? "Q" : "q"; }
    bool isValidMove(int fromX, int fromY, int toX, int toY,
        const std::vector<std::vector<Piece*>>& board) override {
        return (fromX == toX || fromY == toY || abs(fromX - toX) == abs(fromY - toY));
    }
    int getValue() override { return 9; }
};

class Rook : public Piece {
public:
    Rook(Color c) : Piece(c) {}
    std::string getName() override { return color == WHITE ? "R" : "r"; }
    bool isValidMove(int fromX, int fromY, int toX, int toY,
        const std::vector<std::vector<Piece*>>& board) override {
        return (fromX == toX || fromY == toY);
    }
    int getValue() override { return 5; }
};

class Bishop : public Piece {
public:
    Bishop(Color c) : Piece(c) {}
    std::string getName() override { return color == WHITE ? "B" : "b"; }
    bool isValidMove(int fromX, int fromY, int toX, int toY,
        const std::vector<std::vector<Piece*>>& board) override {
        return (abs(fromX - toX) == abs(fromY - toY));
    }
    int getValue() override { return 3; }
};

class Knight : public Piece {
public:
    Knight(Color c) : Piece(c) {}
    std::string getName() override { return color == WHITE ? "N" : "n"; }
    bool isValidMove(int fromX, int fromY, int toX, int toY,
        const std::vector<std::vector<Piece*>>& board) override {
        return (abs(fromX - toX) == 2 && abs(fromY - toY) == 1) ||
               (abs(fromX - toX) == 1 && abs(fromY - toY) == 2);
    }
    int getValue() override { return 3; }
};

class Pawn : public Piece {
public:
    Pawn(Color c) : Piece(c) {}
    std::string getName() override { return color == WHITE ? "P" : "p"; }
    bool isValidMove(int fromX, int fromY, int toX, int toY,
        const std::vector<std::vector<Piece*>>& board) override {
        int direction = (color == WHITE) ? -1 : 1;
        int startRow = (color == WHITE) ? 6 : 1;

        if (fromY == toY && toX == fromX + direction && !board[toX][toY]) return true;
        if (fromY == toY && fromX == startRow && toX == fromX + 2 * direction &&
            !board[toX][toY] && !board[fromX + direction][toY]) return true;
        if (abs(fromY - toY) == 1 && toX == fromX + direction &&
            board[toX][toY] && board[toX][toY]->getColor() != color) return true;

        return false;
    }
    int getValue() override { return 1; }
};

// Draws the board
void drawGrid(const std::vector<std::vector<Piece*>>& squares) {
    std::cout << "    A   B   C   D   E   F   G   H\n";
    std::cout << "  +---+---+---+---+---+---+---+---+\n";
    for (int i = 0; i < 8; ++i) {
        std::cout << 8 - i << " |";
        for (int j = 0; j < 8; ++j) {
            if (squares[i][j]) std::cout << " " << squares[i][j]->getName() << " |";
            else std::cout << "   |";
        }
        std::cout << " " << 8 - i << "\n";
        std::cout << "  +---+---+---+---+---+---+---+---+\n";
    }
    std::cout << "    A   B   C   D   E   F   G   H\n\n";
}

// Board class
class Board {
public:
    std::vector<std::vector<Piece*>> squares;
    bool whiteToMove = true;

    Board();
    void display();
    bool movePiece(int fromX, int fromY, int toX, int toY);
    bool isInCheck(Color color);
    bool isCheckmate(Color color);
    ~Board();
};

Board::Board() {
    squares.resize(8, std::vector<Piece*>(8, nullptr));
    squares[7][0] = new Rook(WHITE); squares[7][1] = new Knight(WHITE); squares[7][2] = new Bishop(WHITE);
    squares[7][3] = new Queen(WHITE); squares[7][4] = new King(WHITE); squares[7][5] = new Bishop(WHITE);
    squares[7][6] = new Knight(WHITE); squares[7][7] = new Rook(WHITE);
    for (int i = 0; i < 8; ++i) squares[6][i] = new Pawn(WHITE);

    squares[0][0] = new Rook(BLACK); squares[0][1] = new Knight(BLACK); squares[0][2] = new Bishop(BLACK);
    squares[0][3] = new Queen(BLACK); squares[0][4] = new King(BLACK); squares[0][5] = new Bishop(BLACK);
    squares[0][6] = new Knight(BLACK); squares[0][7] = new Rook(BLACK);
    for (int i = 0; i < 8; ++i) squares[1][i] = new Pawn(BLACK);
}

void Board::display() { drawGrid(squares); }

// Move the piece from x,y coordinates to new x,y coordinates
bool Board::movePiece(int fromX, int fromY, int toX, int toY) {
    if (!squares[fromX][fromY] || (whiteToMove != (squares[fromX][fromY]->getColor() == WHITE))) return false;
    if (!squares[fromX][fromY]->isValidMove(fromX, fromY, toX, toY, squares)) return false;
    if (squares[toX][toY] && squares[toX][toY]->getColor() == squares[fromX][fromY]->getColor()) return false;
    delete squares[toX][toY];
    squares[toX][toY] = squares[fromX][fromY];
    squares[fromX][fromY] = nullptr;
    whiteToMove = !whiteToMove;
    return true;
}

//Evaluates the situation and checks of the game
bool Board::isInCheck(Color color) {
    int kx = -1, ky = -1;
    for (int x = 0; x < 8; ++x)
        for (int y = 0; y < 8; ++y)
            if (squares[x][y] && squares[x][y]->isKing() && squares[x][y]->getColor() == color)
                { kx = x; ky = y; }
    for (int x = 0; x < 8; ++x)
        for (int y = 0; y < 8; ++y)
            if (squares[x][y] && squares[x][y]->getColor() != color && squares[x][y]->isValidMove(x, y, kx, ky, squares))
                return true;
    return false;
}

// Gueses the checkmate condition of chess
bool Board::isCheckmate(Color color) {
    if (!isInCheck(color)) return false;
    for (int x = 0; x < 8; ++x)
        for (int y = 0; y < 8; ++y) {
            Piece* p = squares[x][y];
            if (p && p->getColor() == color) {
                for (int i = 0; i < 8; ++i)
                    for (int j = 0; j < 8; ++j) {
                        Piece* captured = squares[i][j];
                        if (p->isValidMove(x, y, i, j, squares)) {
                            squares[i][j] = p; squares[x][y] = nullptr;
                            bool inCheck = isInCheck(color);
                            squares[x][y] = p; squares[i][j] = captured;
                            if (!inCheck) return false;
                        }
                    }
            }
        }
    return true;
}

Board::~Board() {
    for (auto& row : squares)
        for (auto& p : row)
            delete p;
}

// Converts input like "e1" to coordinates as (x, y)
bool parseCoord(const std::string& input, int& x, int& y) {
    if (input.length() != 2) return false;
    char file = std::tolower(input[0]);
    char rank = input[1];
    if (file < 'a' || file > 'h' || rank < '1' || rank > '8') return false;
    y = file - 'a';
    x = 8 - (rank - '0');
    return true;
}

// Main Function — two human players take turns
int main() {
    Board board;
    std::string from, to;
    while (true) {
        board.display();
        if (board.isCheckmate(WHITE)) {
            std::cout << "Checkmate! Black wins.\n";
            break;
        }
        if (board.isCheckmate(BLACK)) {
            std::cout << "Checkmate! White wins.\n";
            break;
        }

        if (board.whiteToMove)
            std::cout << "White to move (e.g., e2 e4): ";
        else
            std::cout << "Black to move (e.g., e7 e5): ";

        std::cin >> from >> to;
        int fx, fy, tx, ty;
        if (!parseCoord(from, fx, fy) || !parseCoord(to, tx, ty) || !board.movePiece(fx, fy, tx, ty)) {
            std::cout << "Invalid move. Try again.\n";
            continue;
        }
    }
    return 0;
}
