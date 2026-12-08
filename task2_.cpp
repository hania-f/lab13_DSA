
#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int marks;
};

// Display student records
void display(Student arr[], int n) {

    cout << "\nName\t\tMarks\n";

    for (int i = 0; i < n; i++) {
        cout << arr[i].name << "\t\t"
             << arr[i].marks << endl;
    }
}

//BUBBLE SORT

void bubbleSort(Student arr[], int n) {

    int comparisons = 0;
    int swaps = 0;

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            comparisons++;

            if (arr[j].marks < arr[j + 1].marks) {

                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                swaps++;
            }
        }
    }

    cout << "\n--- BUBBLE SORT ---";

    display(arr, n);

    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}

//SELECTION SORT

void selectionSort(Student arr[], int n) {

    int comparisons = 0;
    int swaps = 0;

    for (int i = 0; i < n - 1; i++) {

        int maxIndex = i;

        for (int j = i + 1; j < n; j++) {

            comparisons++;

            if (arr[j].marks > arr[maxIndex].marks) {
                maxIndex = j;
            }
        }

        if (maxIndex != i) {

            Student temp = arr[i];
            arr[i] = arr[maxIndex];
            arr[maxIndex] = temp;

            swaps++;
        }
    }

    cout << "\n--- SELECTION SORT ---";

    display(arr, n);

    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}

//INSERTION SORT

void insertionSort(Student arr[], int n) {

    int comparisons = 0;
    int swaps = 0;
    int shifts = 0;

    for (int i = 1; i < n; i++) {

        Student key = arr[i];

        int j = i - 1;

        while (j >= 0) {

            comparisons++;

            if (arr[j].marks < key.marks) {

                arr[j + 1] = arr[j];

                shifts++;

                j--;
            }
            else {
                break;
            }
        }

        arr[j + 1] = key;
    }

    cout << "\n--- INSERTION SORT ---";

    display(arr, n);

    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
    cout << "Shifts: " << shifts << endl;
}

//MAIN FUNCTION

int main() {

    int n;

    cout << "Enter number of students: ";
    cin >> n;

    if (n < 1 || n > 100) {
        cout << "Invalid number of students!";
        return 0;
    }

    Student original[100];
    Student bubble[100];
    Student selection[100];
    Student insertion[100];

    // Input student information
    for (int i = 0; i < n; i++) {

        cout << "\nEnter name of student " << i + 1 << ": ";
        cin >> original[i].name;

        cout << "Enter marks: ";
        cin >> original[i].marks;
    }

    // Display original list
    cout << "\n--- ORIGINAL LIST ---";

    display(original, n);

    // Copy original array into three arrays
    for (int i = 0; i < n; i++) {

        bubble[i] = original[i];

        selection[i] = original[i];

        insertion[i] = original[i];
    }

    // Perform sorting
    bubbleSort(bubble, n);

    selectionSort(selection, n);

    insertionSort(insertion, n);

    // Conclusion
    cout << "\n--- CONCLUSION ---\n";

    cout << "Selection Sort generally performs "
         << "fewer swaps.\n";

    cout << "Insertion Sort is suitable for small "
         << "and nearly sorted data.\n";

    cout << "All three have O(n^2) average "
         << "time complexity.\n";

    return 0;
}
