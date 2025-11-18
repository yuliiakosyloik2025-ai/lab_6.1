#include <iostream>
#include <random>
#include <iomanip>
using namespace std;

// Функція, що повертає випадкове ціле число в заданому діапазоні
int random_number_in_range(mt19937& gen, int const& range_start, int const& range_end) {
    uniform_int_distribution<> distribution(range_start, range_end);
    return distribution(gen);
}

// Рекурсивне заповнення масиву випадковими числами
void fill_array_recursive(int i, int array[], size_t array_length, int const& range_start, int const& range_end, mt19937& gen) {
    if (i == array_length) return; // базовий випадок
    array[i] = random_number_in_range(gen, range_start, range_end);
    fill_array_recursive(i + 1, array, array_length, range_start, range_end, gen);
}

// Обгортка для заповнення
void fill_array(int array[], size_t array_length, int const& range_start, int const& range_end) {
    random_device rd;
    mt19937 gen(rd());
    fill_array_recursive(0, array, array_length, range_start, range_end, gen);
}

// Рекурсивний вивід масиву
void print_array_recursive(int i, int array[], size_t array_length) {
    if (i == array_length) {
        cout << endl;
        return;
    }
    cout << setw(5) << array[i];
    print_array_recursive(i + 1, array, array_length);
}

// Обгортка для виводу
void print_array(int array[], size_t array_length) {
    print_array_recursive(0, array, array_length);
}

// Рекурсивне обчислення суми та кількості елементів, що відповідають критерію
void calculate_elements_sum_recursive(int i, int array[], size_t array_length, int& sum, int& count) {
    if (i == array_length) return;

    // Критерій: усі додатні й непарні
    if (array[i] > 0 && array[i] % 2 != 0) {
        sum += array[i];
        array[i] = 0; // заміна нульом
        count++;
    }

    calculate_elements_sum_recursive(i + 1, array, array_length, sum, count);
}

// Обгортка для обчислення
void calculate_elements_sum(int array[], size_t array_length, int& sum, int& count) {
    sum = 0;
    count = 0;
    calculate_elements_sum_recursive(0, array, array_length, sum, count);
}

int main() {
    const size_t ARRAY_LENGTH = 23;  // масив b із 23 елементів
    const int RANGE_START = -25;     // діапазон (-25 ... 80)
    const int RANGE_END = 80;

    int b[ARRAY_LENGTH];             // назва масиву 'b'
    int sum = 0, count = 0;

    fill_array(b, ARRAY_LENGTH, RANGE_START, RANGE_END);

    cout << "Початковий масив:\n";
    print_array(b, ARRAY_LENGTH);

    calculate_elements_sum(b, ARRAY_LENGTH, sum, count);

    cout << "\nсума = " << sum << "\nКількість елементів = " << count << endl;

    cout << "\nЗмінений масив:\n";
    print_array(b, ARRAY_LENGTH);

    return 0;
}
