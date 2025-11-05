#include <iostream>
#include <vector>
#include <iomanip>

using Matrix = std::vector<std::vector<long long>>;

static Matrix createMatrix(int n) {
    Matrix m(n, std::vector<long long>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            m[i][j] = static_cast<long long>(i) * n + (j + 1);
        }
    }
    return m;
}

static int computePrintWidth(const Matrix &m) {
    int n = static_cast<int>(m.size());
    if (n == 0) return 1;
    long long maxVal = static_cast<long long>(n) * n;
    int width = 1;
    while (maxVal >= 10) {
        maxVal /= 10;
        ++width;
    }
    return width;
}

static void printMatrix(const Matrix &m) {
    int n = static_cast<int>(m.size());
    if (n == 0) {
        std::cout << "(empty)\n";
        return;
    }
    int width = computePrintWidth(m);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << std::setw(width) << m[i][j] << (j + 1 == n ? '\n' : ' ');
        }
    }
}

static void flipHorizontal(Matrix &m) {
    int n = static_cast<int>(m.size());
    for (int i = 0; i < n; ++i) {
        int left = 0, right = n - 1;
        while (left < right) {
            std::swap(m[i][left], m[i][right]);
            ++left;
            --right;
        }
    }
}

static void flipVertical(Matrix &m) {
    int n = static_cast<int>(m.size());
    int top = 0, bottom = n - 1;
    while (top < bottom) {
        std::swap(m[top], m[bottom]);
        ++top;
        --bottom;
    }
}

static void invertValues(Matrix &m) {
    int n = static_cast<int>(m.size());
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            m[i][j] = -m[i][j];
        }
    }
}

static void zeroDiagonals(Matrix &m) {
    int n = static_cast<int>(m.size());
    for (int i = 0; i < n; ++i) {
        m[i][i] = 0;                  // main diagonal
        m[i][n - 1 - i] = 0;          // secondary diagonal
    }
}

static void showMenu() {
    std::cout << "\nMenu:" << '\n'
              << " 1) Redefine dimensions (recreate n x n)" << '\n'
              << " 2) Flip horizontally" << '\n'
              << " 3) Flip vertically" << '\n'
              << " 4) Invert values (multiply by -1)" << '\n'
              << " 5) Zero out both diagonals" << '\n'
              << " 0) Quit" << '\n'
              << "Choose: ";
}

int main() {
    std::cout << "Enter n: ";
    long long nInput;
    if (!(std::cin >> nInput) || nInput <= 0 || nInput > 10000) {
        std::cerr << "Invalid n. Please enter a positive integer (1..10000)." << std::endl;
        return 1;
    }

    int n = static_cast<int>(nInput);
    Matrix matrix = createMatrix(n);

    std::cout << "\nInitial matrix:" << std::endl;
    printMatrix(matrix);

    while (true) {
        showMenu();
        int choice;
        if (!(std::cin >> choice)) {
            std::cerr << "Invalid input. Exiting." << std::endl;
            return 1;
        }
        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1: {
                std::cout << "Enter new n: ";
                long long newN;
                if (!(std::cin >> newN) || newN <= 0 || newN > 10000) {
                    std::cerr << "Invalid n. Must be 1..10000." << std::endl;
                    // clear fail state if needed
                    if (!std::cin) return 1;
                } else {
                    n = static_cast<int>(newN);
                    matrix = createMatrix(n);
                }
                break;
            }
            case 2:
                flipHorizontal(matrix);
                break;
            case 3:
                flipVertical(matrix);
                break;
            case 4:
                invertValues(matrix);
                break;
            case 5:
                zeroDiagonals(matrix);
                break;
            default:
                std::cout << "Unknown option." << std::endl;
                break;
        }

        std::cout << "\nCurrent matrix:" << std::endl;
        printMatrix(matrix);
    }

    return 0;
}


