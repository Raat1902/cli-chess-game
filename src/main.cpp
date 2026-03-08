#include <array>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using Board = std::array<std::array<char, 8>, 8>;

bool isWhite(char p) { return std::isupper(static_cast<unsigned char>(p)); }
bool isBlack(char p) { return std::islower(static_cast<unsigned char>(p)); }
bool sameColor(char a, char b) {
    if (a == ' ' || b == ' ') return false;
    return (isWhite(a) && isWhite(b)) || (isBlack(a) && isBlack(b));
}

bool inBounds(int r, int c) { return r >= 0 && r < 8 && c >= 0 && c < 8; }

int fileToCol(char file) { return file - 'a'; }
int rankToRow(char rank) { return 8 - (rank - '0'); } // '1' -> row 7, '8' -> row 0

bool parseSquare(const std::string& s, int& row, int& col) {
    if (s.size() != 2) return false;
    char f = static_cast<char>(std::tolower(static_cast<unsigned char>(s[0])));
    char r = s[1];
    if (f < 'a' || f > 'h') return false;
    if (r < '1' || r > '8') return false;
    col = fileToCol(f);
    row = rankToRow(r);
    return true;
}

void printBoard(const Board& b) {
    std::cout << "\n     a   b   c   d   e   f   g   h\n";
    std::cout << "   +---+---+---+---+---+---+---+---+\n";
    for (int r = 0; r < 8; r++) {
        std::cout << " " << (8 - r) << " |";
        for (int c = 0; c < 8; c++) {
            std::cout << " " << b[r][c] << " |";
        }
        std::cout << " " << (8 - r) << "\n";
        std::cout << "   +---+---+---+---+---+---+---+---+\n";
    }
    std::cout << "     a   b   c   d   e   f   g   h\n";
    std::cout << "   (White = CAPITAL, Black = lowercase)\n\n";
}

bool pathClearStraight(const Board& b, int r1, int c1, int r2, int c2) {
    int dr = (r2 > r1) ? 1 : (r2 < r1 ? -1 : 0);
    int dc = (c2 > c1) ? 1 : (c2 < c1 ? -1 : 0);

    int r = r1 + dr;
    int c = c1 + dc;
    while (r != r2 || c != c2) {
        if (b[r][c] != ' ') return false;
        r += dr;
        c += dc;
    }
    return true;
}

bool validPawnMove(const Board& b, char p, int r1, int c1, int r2, int c2) {
    bool white = isWhite(p);
    int dir = white ? -1 : 1;                   // white goes up (row decreases)
    int startRow = white ? 6 : 1;               // white pawns on rank 2 (row 6), black on rank 7 (row 1)

    int dr = r2 - r1;
    int dc = c2 - c1;

    char target = b[r2][c2];

    // forward 1
    if (dc == 0 && dr == dir && target == ' ') return true;

    // forward 2 from start
    if (dc == 0 && r1 == startRow && dr == 2 * dir) {
        int midRow = r1 + dir;
        if (b[midRow][c1] == ' ' && target == ' ') return true;
    }

    // capture
    if (std::abs(dc) == 1 && dr == dir && target != ' ' && !sameColor(p, target)) return true;

    return false;
}

bool validKnightMove(int r1, int c1, int r2, int c2) {
    int dr = std::abs(r2 - r1);
    int dc = std::abs(c2 - c1);
    return (dr == 2 && dc == 1) || (dr == 1 && dc == 2);
}

bool validKingMove(int r1, int c1, int r2, int c2) {
    int dr = std::abs(r2 - r1);
    int dc = std::abs(c2 - c1);
    return dr <= 1 && dc <= 1 && (dr + dc) > 0;
}

bool isDiagonal(int r1, int c1, int r2, int c2) {
    return std::abs(r2 - r1) == std::abs(c2 - c1) && (r1 != r2);
}

bool isStraight(int r1, int c1, int r2, int c2) {
    return (r1 == r2 && c1 != c2) || (c1 == c2 && r1 != r2);
}

bool validMove(const Board& b, bool whiteTurn, int r1, int c1, int r2, int c2) {
    if (!inBounds(r1, c1) || !inBounds(r2, c2)) return false;

    char p = b[r1][c1];
    char t = b[r2][c2];

    if (p == ' ') return false;

    if (whiteTurn && !isWhite(p)) return false;
    if (!whiteTurn && !isBlack(p)) return false;

    if (sameColor(p, t)) return false;

    char up = static_cast<char>(std::toupper(static_cast<unsigned char>(p)));

    switch (up) {
        case 'P':
            return validPawnMove(b, p, r1, c1, r2, c2);

        case 'N':
            return validKnightMove(r1, c1, r2, c2);

        case 'B':
            return isDiagonal(r1, c1, r2, c2) && pathClearStraight(b, r1, c1, r2, c2);

        case 'R':
            return isStraight(r1, c1, r2, c2) && pathClearStraight(b, r1, c1, r2, c2);

        case 'Q':
            if (isStraight(r1, c1, r2, c2) || isDiagonal(r1, c1, r2, c2)) {
                return pathClearStraight(b, r1, c1, r2, c2);
            }
            return false;

        case 'K':
            return validKingMove(r1, c1, r2, c2);

        default:
            return false;
    }
}

void maybePromotePawn(Board& b, int r, int c) {
    char p = b[r][c];
    if (p == 'P' && r == 0) b[r][c] = 'Q';
    if (p == 'p' && r == 7) b[r][c] = 'q';
}

Board makeStartingBoard() {
    Board b{};
    for (auto& row : b) row.fill(' ');

    b[0] = {'r','n','b','q','k','b','n','r'};
    b[1] = {'p','p','p','p','p','p','p','p'};
    b[6] = {'P','P','P','P','P','P','P','P'};
    b[7] = {'R','N','B','Q','K','B','N','R'};
    return b;
}

} // namespace

int main() {
    Board board = makeStartingBoard();
    bool whiteTurn = true;

    std::cout << "Welcome to CLI Chess (C++)\n";
    std::cout << "Move format: e2 e4\n";
    std::cout << "Commands: help, exit\n";
    std::cout << "Note: This version is SIMPLE (no check/checkmate, no castling, no en passant).\n";

    printBoard(board);

    while (true) {
        std::cout << (whiteTurn ? "White" : "Black") << "'s move > ";
        std::string line;
        if (!std::getline(std::cin, line)) break;

        if (line == "exit") break;
        if (line == "help") {
            std::cout << "Type moves like: e2 e4\n";
            std::cout << "Type: exit\n\n";
            continue;
        }

        std::istringstream iss(line);
        std::string from, to;
        iss >> from >> to;

        int r1, c1, r2, c2;
        if (!parseSquare(from, r1, c1) || !parseSquare(to, r2, c2)) {
            std::cout << "❌ Invalid input. Example: e2 e4\n";
            continue;
        }

        if (!validMove(board, whiteTurn, r1, c1, r2, c2)) {
            std::cout << "❌ Illegal move for that piece (or blocked / wrong turn).\n";
            continue;
        }

        char captured = board[r2][c2];
        board[r2][c2] = board[r1][c1];
        board[r1][c1] = ' ';
        maybePromotePawn(board, r2, c2);

        if (captured == 'K') {
            printBoard(board);
            std::cout << "Black wins! (White king captured)\n";
            break;
        }
        if (captured == 'k') {
            printBoard(board);
            std::cout << "White wins! (Black king captured)\n";
            break;
        }

        whiteTurn = !whiteTurn;
        printBoard(board);
    }

    std::cout << "Thanks for playing!\n";
    return 0;
}