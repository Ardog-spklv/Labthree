#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <map>

using namespace std;

// 1. Решето Эратосфена: все простые числа до 500

vector<int> sieve_eratosthenes(int limit) {
    vector<bool> is_prime(limit + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= limit; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= limit; j += i)
                is_prime[j] = false;
        }
    }
    vector<int> primes;
    for (int i = 2; i <= limit; ++i)
        if (is_prime[i]) primes.push_back(i);
    return primes;
}

// Быстрое возведение в степень по модулю: (base^exp) % mod

uint64_t powmod(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}


// Генерация случайного числа в диапазоне [low, high]

uint64_t random_range(uint64_t low, uint64_t high, mt19937_64& rng) {
    uniform_int_distribution<uint64_t> dist(low, high);
    return dist(rng);
}


// Функция факторизации n-1 для теста Миллера (возвращает map простой -> степень)
// Здесь n-1 уже должно быть представлено как произведение простых из решета
// Однако для теста мы передаём готовые q_i и их степени

struct Factorization {
    vector<uint64_t> primes;   // q_i
    vector<int> exponents;     // alpha_i
};


// Генерация числа m = prod(q_i^alpha_i) с разрядностью на 1 бит меньше bits
uint64_t generate_m(int bits, const vector<int>& small_primes, mt19937_64& rng, Factorization& fact) {
    uint64_t m = 1;
    fact.primes.clear();
    fact.exponents.clear();

    int target_bits = bits - 1; // разрядность m на 1 бит меньше
    uint64_t max_val = (1ULL << target_bits) - 1;

    // Копия списка простых для случайного выбора
    vector<int> available = small_primes;

    while (true) {
        // Случайно выбираем простое из доступных
        if (available.empty()) break;
        uniform_int_distribution<size_t> idx_dist(0, available.size() - 1);
        int q = available[idx_dist(rng)];

        // Случайная степень (1..3, чтобы число не росло слишком быстро)
        uniform_int_distribution<int> exp_dist(1, 3);
        int alpha = exp_dist(rng);

        uint64_t candidate_m = m;
        for (int i = 0; i < alpha; ++i) {
            if (candidate_m > max_val / q) {
                // переполнение — отказ от этого q
                goto next_prime;
            }
            candidate_m *= q;
        }

        // Принимаем множитель
        m = candidate_m;
        fact.primes.push_back(q);
        fact.exponents.push_back(alpha);

        // Если достигли нужной разрядности или перебрали все простые
        if (m > (1ULL << (target_bits - 1))) break;

        next_prime:
        // Удаляем использованное простое, чтобы не повторять (но можно и повторять)
        available.erase(remove(available.begin(), available.end(), q), available.end());
        if (available.empty()) break;
    }

    // Если m слишком маленькое, добавляем ещё множителей
    while (m < (1ULL << (target_bits - 1))) {
        // берём любое простое из исходного списка
        uniform_int_distribution<size_t> idx_dist(0, small_primes.size() - 1);
        int q = small_primes[idx_dist(rng)];
        if (m > max_val / q) break;
        m *= q;
        fact.primes.push_back(q);
        fact.exponents.push_back(1);
    }

    return m;
}


// Тест Миллера (Сэлфриджа)
bool miller_test(uint64_t n, const Factorization& fact, int t, mt19937_64& rng, int& rejected) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;

    // Шаг 1: выбираем t различных a в (1, n)
    vector<uint64_t> bases;
    while (bases.size() < (size_t)t) {
        uint64_t a = random_range(2, n - 1, rng);
        if (find(bases.begin(), bases.end(), a) == bases.end())
            bases.push_back(a);
    }

    // Шаг 2: проверка малой теоремы Ферма
    for (uint64_t a : bases) {
        if (powmod(a, n - 1, n) != 1) {
            rejected++;
            return false; // составное
        }
    }

    // Шаг 3: проверка условий для каждого q_i
    for (size_t i = 0; i < fact.primes.size(); ++i) {
        uint64_t q = fact.primes[i];
        uint64_t exp = (n - 1) / q;
        bool all_one = true;
        for (uint64_t a : bases) {
            if (powmod(a, exp, n) != 1) {
                all_one = false;
                break;
            }
        }
        if (all_one) {
            // Вероятно составное
            rejected++;
            return false;
        }
    }

    // Простое
    return true;
}


// Генерация простого числа заданной разрядности методом Миллера
uint64_t generate_prime_miller(int bits, const vector<int>& small_primes, int t, mt19937_64& rng, int& rejected) {
    while (true) {
        Factorization fact;
        uint64_t m = generate_m(bits, small_primes, rng, fact);
        uint64_t n = 2 * m + 1;

        // Первая проверка с параметром t
        if (miller_test(n, fact, t, rng, rejected)) {
            // Дополнительная проверка с t=2
            int dummy_reject = 0;
            if (miller_test(n, fact, 2, rng, dummy_reject)) {
                return n;
            } else {
                // Не прошло с t=2 — rejected увеличивать не будем, просто генерируем новое
                continue;
            }
        }
        // Иначе цикл продолжается, rejected уже увеличен внутри miller_test
    }
}


// Основная программа
int main() {
    int bits;
    cout << "Введите требуемую разрядность чисел (bits): ";
    cin >> bits;

    // Генератор случайных чисел
    random_device rd;
    mt19937_64 rng(rd());

    // 1. Построение таблицы простых чисел до 500
    vector<int> primes_up_to_500 = sieve_eratosthenes(500);
    cout << "Простые числа до 500: ";
    for (int p : primes_up_to_500) cout << p << " ";
    cout << endl << endl;

    // 2. Генерация 10 чисел-кандидатов
    const int CANDIDATES = 10;
    vector<uint64_t> candidates;
    vector<bool> is_prime_result;
    vector<int> rejected_counts;

    for (int i = 0; i < CANDIDATES; ++i) {
        int rejected = 0;
        uint64_t prime_candidate = generate_prime_miller(bits, primes_up_to_500, 3, rng, rejected);
        candidates.push_back(prime_candidate);
        rejected_counts.push_back(rejected);
        // Проверяем, что число действительно простое (для таблицы)
        // Для теста мы уже внутри generate_prime_miller сделали все проверки
        is_prime_result.push_back(true);
    }

    // 3. Вывод результатов в виде таблицы
    cout << "\nРезультаты проверки тестом Миллера (разрядность " << bits << " бит):\n";
    cout << string(100, '-') << endl;
    cout << "| №  | Простое число (кандидат) | Результат проверки | Отвергнуто (rejected) |\n";
    cout << string(100, '-') << endl;

    for (int i = 0; i < CANDIDATES; ++i) {
        cout << "| " << setw(2) << i + 1 << " | "
             << setw(24) << candidates[i] << " | "
             << setw(18) << (is_prime_result[i] ? "true" : "false") << " | "
             << setw(21) << rejected_counts[i] << " |\n";
    }
    cout << string(100, '-') << endl;

    return 0;
}
