#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>
#include "../DataStructure/TMatrix.h"
#include "../DataStructure/TTriangleMatrix.h"
#include "../lib_set/set.h"

namespace {

void clear_cin() {
  std::cin.clear();
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void print_square_matrix(const TMatrix<double>& m) {
  for (size_t i = 0; i < m.size(); ++i) {
    std::cout << "[ ";
    for (size_t j = 0; j < m.size(); ++j) {
      std::cout << m[i][j];
      if (j + 1 < m.size()) {
        std::cout << ' ';
      }
    }
    std::cout << " ]\n";
  }
}

TMatrix<double> read_square_matrix(size_t n, const char* name) {
  TMatrix<double> m(n);
  std::cout << "Enter elements of matrix " << name << " (" << n << "x" << n << "):\n";
  for (size_t i = 0; i < n; ++i) {
    for (size_t j = 0; j < n; ++j) {
      while (!(std::cin >> m[i][j])) {
        std::cout << "Invalid input, try again: ";
        clear_cin();
      }
    }
  }
  return m;
}

TTriangleMatrix<double> read_triangle_matrix(size_t n, const char* name) {
  TTriangleMatrix<double> m(n);
  std::cout << "Enter elements of upper triangle matrix " << name
            << " (row i from main diagonal to end):\n";
  for (size_t i = 0; i < n; ++i) {
    std::cout << "Row " << i << " (" << (n - i) << " elems): ";
    for (size_t j = i; j < n; ++j) {
      double val = 0.0;
      while (!(std::cin >> val)) {
        std::cout << "Invalid input, try again: ";
        clear_cin();
      }
      m[i][j] = val;
    }
  }
  return m;
}

void run_square_calculator() {
  size_t n = 0;
  std::cout << "Square matrix size N: ";
  if (!(std::cin >> n) || n == 0) {
    clear_cin();
    std::cout << "Invalid size.\n";
    return;
  }

  TMatrix<double> a = read_square_matrix(n, "A");
  TMatrix<double> b = read_square_matrix(n, "B");

  std::cout << "\nSelect operation:\n"
            << "1. A + B\n"
            << "2. A - B\n"
            << "3. A * B\n"
            << "4. Compare A == B\n> ";
  int op = 0;
  if (!(std::cin >> op)) {
    clear_cin();
    std::cout << "Invalid operation.\n";
    return;
  }

  std::cout << "\nResult:\n";
  if (op == 1) {
    print_square_matrix(a + b);
  } else if (op == 2) {
    print_square_matrix(a - b);
  } else if (op == 3) {
    print_square_matrix(a * b);
  } else if (op == 4) {
    std::cout << (a == b ? "Matrices are equal\n" : "Matrices are not equal\n");
  } else {
    std::cout << "Unknown operation.\n";
  }
}

void run_triangle_calculator() {
  size_t n = 0;
  std::cout << "Triangle matrix size N: ";
  if (!(std::cin >> n) || n == 0) {
    clear_cin();
    std::cout << "Invalid size.\n";
    return;
  }

  TTriangleMatrix<double> a = read_triangle_matrix(n, "A");
  TTriangleMatrix<double> b = read_triangle_matrix(n, "B");

  std::cout << "\nSelect operation:\n"
            << "1. A + B\n"
            << "2. A - B\n"
            << "3. Print A and B\n> ";
  int op = 0;
  if (!(std::cin >> op)) {
    clear_cin();
    std::cout << "Invalid operation.\n";
    return;
  }

  std::cout << "\nResult:\n";
  if (op == 1) {
    std::cout << (a + b);
  } else if (op == 2) {
    std::cout << (a - b);
  } else if (op == 3) {
    std::cout << "Matrix A:\n" << a << "Matrix B:\n" << b;
  } else {
    std::cout << "Unknown operation.\n";
  }
}

void run_sieve_of_eratosthenes() {
  size_t max_num = 0;
  std::cout << "Enter upper bound N (>= 2): ";
  if (!(std::cin >> max_num) || max_num < 2) {
    clear_cin();
    std::cout << "Invalid upper bound.\n";
    return;
  }

  Set primes(max_num);
  for (size_t i = 2; i <= max_num; ++i) {
    primes.insert(i);
  }

  for (size_t p = 2; p * p <= max_num; ++p) {
    if (primes.is_member(p)) {
      for (size_t multiple = p * p; multiple <= max_num; multiple += p) {
        primes.erase(multiple);
      }
    }
  }

  std::cout << "Prime numbers in [2, " << max_num << "]:\n" << primes << "\n";
}

}  // namespace

int main() {
  std::cout << "=== DataStructure Application ===\n";
  while (true) {
    std::cout << "\nMode:\n"
              << "1. Square matrices (TMatrix)\n"
              << "2. Upper triangle matrices (TTriangleMatrix)\n"
              << "3. Sieve of Eratosthenes (Set)\n"
              << "0. Exit\n> ";
    int mode = -1;
    if (!(std::cin >> mode)) {
      clear_cin();
      std::cout << "Invalid input.\n";
      continue;
    }

    if (mode == 0) {
      break;
    }

    try {
      if (mode == 1) {
        run_square_calculator();
      } else if (mode == 2) {
        run_triangle_calculator();
      } else if (mode == 3) {
        run_sieve_of_eratosthenes();
      } else {
        std::cout << "Unknown mode.\n";
      }
    } catch (const std::exception& ex) {
      std::cout << "Error: " << ex.what() << "\n";
    }
  }
  return 0;
}
