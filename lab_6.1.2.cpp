#include <iostream>
#include <random>
#include <iomanip>

//повертає ціле число в заданому діапазоні
int random_number_in_range(std::mt19937& gen, int const& range_start, int const& range_end) {
    std::uniform_int_distribution<> distribution(range_start, range_end);  //бере ранд. число в заданому діапазоні
    return distribution(gen);
}

//заповнює масив випадк. числами
void fill_array(int array[], size_t array_length, int const& range_start, int const& range_end) {
    std::random_device random_device;
    std::mt19937 gen(random_device());

    for (int i = 0; i < array_length; i++) {
        array[i] = random_number_in_range(gen, range_start, range_end);
    }
}

//вивід масиву
void print_array(int array[], size_t array_length) {
    for (int i = 0; i < array_length; i++) {
        std::cout << std::setw(5) << array[i];
    }
    std::cout << std::endl;
}

//рахує суму елементів і кількість порахованих за критерієм
void calculate_elements_sum(int array[], size_t array_length, int& sum, int& count) {

    sum = 0;
    count = 0;

    for (int i = 0; i < array_length; i++) {
        // критерій: усі додатні і непарні
        if (array[i] > 0 && array[i] % 2 != 0) {
            sum += array[i];
            array[i] = 0; // заміна нульом
            count++;
        }
    }
}

int main() {

    const size_t ARRAY_LENGTH = 23;   // масив b із 23 елементів
    const int RANGE_START = -25;      // діапазон (-25 ,..., 80)
    const int RANGE_END = 80;

    int b[ARRAY_LENGTH];              // назва масиву 'b' (згідно з умовою)

    int sum = 0, count = 0;

    fill_array(b, ARRAY_LENGTH, RANGE_START, RANGE_END);   // масив заповнюється рандомними числами

    std::cout << "Starts masive:\n";
    print_array(b, ARRAY_LENGTH);                         // масив виводиться

    calculate_elements_sum(b, ARRAY_LENGTH, sum, count);   // обчислення суми, кількості і заміна

    std::cout << "\nSum = " << sum << "\nElements count = " << count << std::endl;

    std::cout << "\nModificated masive:\n";
    print_array(b, ARRAY_LENGTH);                         // змінений масив виводиться

    return 0;
}
