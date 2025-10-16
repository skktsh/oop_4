#include "application.h"
#include "array.h"
#include "polynom.h"
#include <iostream>

using namespace std;

Application::Application() {

}

int Application::outputArray() {
    int choice;
    int choiceLength;
    int sortLength;
    number newElement;

    Array* array = new Array(0);

    while (true) {
        menuArray();
        int choice;
        cout << "Please, choose what you want to do: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Please, enter the length of the array" << endl;
            cin >> choiceLength;

            array = new Array(choiceLength);
            break;
        case 2:
            cout << "Please, enter " << choiceLength << " elements you want to add to the array" << endl;

            array->fillArray();
            break;
        case 3:
            cout << "The mean value equals " << array->mean() << endl;
            cout << "The standard deviation equals " << array->standardDeviation() << endl;
            break;
        case 4:
            cout << "The array was sorted in an ascending order. ";

            sortLength = array->findLength();
            array->quicksort(sortLength - 1, 0, true);
            array->printArray();

            cout << "The array was sorted in a descending order. ";

            sortLength = array->findLength();
            array->quicksort(sortLength - 1, 0, false);
            array->printArray();
            break;
        case 5:
            cout << "Please, enter the new size of the array" << endl;

            int newLength;
            cin >> newLength;

            array->changeArraySize(newLength);
            break;
        case 6:
            int index;

            cout << "Please, enter an index of the element you want to change and a new element. (Note: the first number in an array has an index equal 0)" << endl;
            cin >> index;
            cin >> newElement;

            array->changeElement(index, newElement);
            break;
        case 7:
            array->printArray();
            break;
        case 8:
            return 0;
        default:
            cout << "There is no such option. Please, try again." << endl;
        }
    }

    delete[] array;
}

int Application::outputMenu() {
    int choice;
    while (true) {
        menu();
        cout << "Please, choose what you want to do: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            outputArray();
            break;

        case 2:
            outputPolynom();
            break;

        case 3:
            return 0;

        default:
            cout << "There is no such option. Please, try again." << endl;
        }
    }
}


int Application::outputPolynom() {
    Polynom* polynom = new Polynom;
    int choise;
    number coefficient;
    number root;
    number* roots = nullptr;
    int rootsCount = 0;

    while (true) {
        menuPolynom();
        cin >> choise;
        switch (choise) {
        case 1:

            if (roots != nullptr) {
                delete[] roots;
                roots = nullptr;
                rootsCount = 0;
            }
            cout << "Please, enter the value of the coefficient an = ";
            cin >> coefficient;
            cout << "Please, enter the roots of the polynom: " << endl;
            roots = new number[rootsCount];

            while (cin >> root) {
                number* reserve = new number[rootsCount + 1];
                for (int i = 0; i < rootsCount; i++) {
                    reserve[i] = roots[i];
                }
                reserve[rootsCount] = root;
                rootsCount++;
                delete[] roots;
                roots = reserve;
                if (cin.peek() == '\n') {
                    break;
                }
            }

            delete polynom;
            polynom = polynom->fill(coefficient, roots, rootsCount + 1);
            break;

        case 2:
            cout << "Please, enter a new coefficient: " << endl;
            cin >> coefficient;
            delete polynom;
            polynom = polynom->fill(coefficient, roots, rootsCount + 1);
            break;

        case 3:
            int index;
            cout << "Please, enter the root index: ";
            cin >> index;
            if (rootsCount == 0) {
                cout << "The roots of the polynom are empty" << endl;
                break;
            }
            cout << "Please, enter a new root: ";
            cin >> *(roots + index);
            delete polynom;
            polynom = polynom->fill(coefficient, roots, rootsCount + 1);
            break;

        case 4:
            int point;
            cout << "Please, enter the point where you want to calculate the value: ";
            cin >> point;
            cout << "p(" << point << ") = " << polynom->point(point) << endl;
            break;

        case 5:
            cout << *polynom << endl;
            break;

        case 6:
            delete polynom;
            polynom = nullptr;
            return 0;

        default:
            cout << "There is no such option. Please, try again." << endl;

        }
    }
}





void Application::menuArray() {
    cout << "1 - Create an array with a certain length" << endl;
    cout << "2 - Add input numbers to the array" << endl;
    cout << "3 - Find a mean value and a standard deviation" << endl;
    cout << "4 - Sort an array in ascending and descending order" << endl;
    cout << "5 - Change array size" << endl;
    cout << "6 - Change selected element of the array" << endl;
    cout << "7 - Display the current array" << endl;
    cout << "8 - Exit" << endl;
}

void Application::menuPolynom() {
    cout << "1 - Create a polynom" << endl;
    cout << "2 - Change the coefficient of the polynom" << endl;
    cout << "3 - Change the root of the polynom" << endl;
    cout << "4 - Calculate the values at a given point" << endl;
    cout << "5 - Display the current polinom" << endl;
    cout << "6 - Exit" << endl;
}

void Application::menu() {
    cout << "1 - Select actions with an array" << endl;
    cout << "2 - Choose actions with a polynom" << endl;
    cout << "3 - Exit" << endl;
}

