// NumberArray.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

class NumberArray {
private:
    double* array;
    int size;
    static const int MAX_SIZE = 10; // Default max size of the array

    // Function to validate the index
    bool isValidIndex(int index) const;

public:
    // Constructor and Destructor
    NumberArray(int size = MAX_SIZE); // Constructor with default size
    ~NumberArray();                   // Destructor to release memory

    // Member functions
    void setNumber(int index, double value); // Store a number in the array
    double getNumber(int index) const;       // Retrieve a number from the array
    double getMinValue() const;              // Return the minimum value
    double getMaxValue() const;              // Return the maximum value
    double getAverage() const;               // Return the average value
    void print() const;                      // Print all values in the array
};

#include <iostream>
#include <limits> // For numeric_limits

// Constructor to initialize the array with a specified size
NumberArray::NumberArray(int size) {
    // Ensure the size is not larger than MAX_SIZE and not less than 1
    if (size <= 0) {
        this->size = MAX_SIZE;
    }
    else {
        this->size = (size <= MAX_SIZE ? size : MAX_SIZE);
    }

    array = new double[this->size](); // Dynamically allocate and zero-initialize
    std::cout << "Constructor: Array of size " << this->size << " created.\n";
}

// Destructor to free allocated memory
NumberArray::~NumberArray() {
    delete[] array;
    std::cout << "Destructor: Array of size " << size << " destroyed.\n";
}

// Function to validate the index
bool NumberArray::isValidIndex(int index) const {
    return index >= 0 && index < size;
}

// Store a number at a specific index
void NumberArray::setNumber(int index, double value) {
    if (isValidIndex(index)) {
        array[index] = value;
    }
    else {
        std::cout << "Error: Invalid index " << index << ".\n";
    }
}

// Retrieve the number stored at a specific index
double NumberArray::getNumber(int index) const {
    if (isValidIndex(index)) {
        return array[index];
    }
    else {
        std::cout << "Error: Invalid index " << index << ".\n";
        return std::numeric_limits<double>::quiet_NaN(); // Return NaN for invalid index
    }
}

// Find and return the minimum value in the array
double NumberArray::getMinValue() const {
    double min = std::numeric_limits<double>::max();
    for (int i = 0; i < size; i++) {
        if (array[i] < min) {
            min = array[i];
        }
    }
    return min;
}

// Find and return the maximum value in the array
double NumberArray::getMaxValue() const {
    double max = std::numeric_limits<double>::lowest();
    for (int i = 0; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

// Calculate and return the average of the values in the array
double NumberArray::getAverage() const {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum / size;
}

// Print the values of the array
void NumberArray::print() const {
    for (int i = 0; i < size; i++) {
        std::cout << array[i] << " ";
    }
    std::cout << std::endl;
}

#include <iostream>

int main() {
    // Testing default constructor and parameterized constructor
    NumberArray arr;      // Default size (MAX_SIZE = 10)
    NumberArray arr2(5);  // Custom size

    // Store some values in the first array
    arr.setNumber(0, 10.5);
    arr.setNumber(1, 20.0);
    arr.setNumber(2, 30.5);
    arr.setNumber(3, 40.0);
    arr.setNumber(4, 50.5);

    // Store some values in the second array
    arr2.setNumber(0, 1.5);
    arr2.setNumber(1, 2.5);
    arr2.setNumber(2, 3.5);
    arr2.setNumber(3, 4.5);
    arr2.setNumber(4, 5.5);

    // Test printing the arrays
    std::cout << "Array 1 values: ";
    arr.print();

    std::cout << "Array 2 values: ";
    arr2.print();

    // Test the getter functions
    std::cout << "Array 1 - Min value: " << arr.getMinValue() << std::endl;
    std::cout << "Array 1 - Max value: " << arr.getMaxValue() << std::endl;
    std::cout << "Array 1 - Average: " << arr.getAverage() << std::endl;

    std::cout << "Array 2 - Min value: " << arr2.getMinValue() << std::endl;
    std::cout << "Array 2 - Max value: " << arr2.getMaxValue() << std::endl;
    std::cout << "Array 2 - Average: " << arr2.getAverage() << std::endl;

    // Test for invalid index
    arr.setNumber(10, 100.0); // Invalid index (out of bounds)

    return 0;
}