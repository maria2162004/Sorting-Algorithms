#include "SortingAlgorithms.h"
#include <fstream>
#include <chrono>  // For high_resolution_clock::now() and duraion_cast<duration>
#include <iomanip> // For std::setprecision()
using namespace std::chrono;
//-----------------------------------------------
enum choice
{
    Exit,
    Insertion,
    Selection,
    Bubble,
    Shell,
    Merge,
    Quick,
    Count,
    Radix,
    Bucket
};
//-----------------------------------------------
class SortingApp
{
private:
    choice userChoice;
    //-------------------------------------------

    // * User Interactions Functions
    //-------------------------------------------
    bool digitInput(string &temp)
    {
        getline(cin >> ws, temp);
        if (temp.size() != 1)
            return false;
        if (temp[0] > 57 || temp[0] < 48)
            return false;
        return true;
    }
    //-------------------------------------------
    void cin_choice()
    {
        string temp = "";
        while (!digitInput(temp))
        {
            cout << "\nPlease enter a valid number: ";
        }
        userChoice = static_cast<choice>(stoi(temp));
    }
    // ------------------------------------------
    void setUserChoice()
    {
        cout << "Enter your choice: ";
        cin_choice();
    }
    // ------------------------------------------
    void header()
    {
        system("cls");
        cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+\n";
        cout << "+        MGMV++ Original        +\n";
        cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+\n";
    }
    // ------------------------------------------
    void mainMenu()
    {
        header();
        cout << "---------------------------------" << endl;
        cout << "Choose a Sorting Algorithm:" << endl;
        cout << "---------------------------------" << endl;
        cout << "1. Insertion Sort" << endl;
        cout << "2. Selection Sort" << endl;
        cout << "3. Bubble Sort" << endl;
        cout << "4. Shell Sort" << endl;
        cout << "5. Merge Sort" << endl;
        cout << "6. Quick Sort" << endl;
        cout << "7. Count Sort (Only for Integers)" << endl;
        cout << "8. Radix Sort (Only for Integers)" << endl;
        cout << "9. Bucket Sort" << endl;
        cout << "0. exit" << endl;
        cout << "---------------------------------" << endl;
    }
    // ------------------------------------------
    void sortingDisplay()
    {
        header();
        switch (userChoice)
        {
        case Insertion:
            cout << "Sorting Using Insertion Sort..." << endl;
            break;
        case Selection:
            cout << "Sorting Using Selection Sort..." << endl;
            break;
        case Bubble:
            cout << "Sorting Using Bubble Sort..." << endl;
            break;
        case Shell:
            cout << "Sorting Using Shell Sort..." << endl;
            break;
        case Merge:
            cout << "Sorting Using Merge Sort..." << endl;
            break;
        case Quick:
            cout << "Sorting Using Quick Sort..." << endl;
            break;
        case Count:
            cout << "Sorting Using Count Sort..." << endl;
            break;
        case Radix:
            cout << "Sorting Using Radix Sort..." << endl;
            break;
        case Bucket:
            cout << "Sorting Using Bucket Sort..." << endl;
            break;
        }
    }
    // ------------------------------------------

    // * Generate & Read Testcases
    // ------------------------------------------
    void generateIntegers(int tescasesNumber, int arraySize)
    {
        srand(time(0));
        fstream file;
        file.open("Problem4-TestCases.txt", ios::out);
        for (int i = 0; i < tescasesNumber; i++)
        {
            short intTemp = 0;
            for (int j = 0; j < arraySize; j++)
            {
                intTemp = (rand() % 100) + 1;
                file << intTemp;
                if (j < arraySize - 1)
                    file << ' ';
            }
            file << endl;
        }
        file.close();
    }
    // ------------------------------------------
    void generateFloats(int tescasesNumber, int arraySize)
    {
        srand(time(0));
        fstream file;
        file.open("Problem4-TestCases.txt", ios::app);
        for (int i = 0; i < tescasesNumber; i++)
        {
            float floatTemp = 0;
            for (int j = 0; j < arraySize; j++)
            {
                floatTemp = (rand() % 100) + 1;
                floatTemp += ((rand() % 100) / 100.0);
                file << floatTemp;
                if (j < arraySize - 1)
                    file << ' ';
            }
            file << endl;
        }
        file.close();
    }
    // ------------------------------------------
    void generateChars(int tescasesNumber, int arraySize)
    {
        srand(time(0));
        fstream file;
        file.open("Problem4-TestCases.txt", ios::app);
        for (int i = 0; i < tescasesNumber; i++)
        {
            char charTemp;
            for (int j = 0; j < arraySize; j++)
            {
                charTemp = (char)((rand() % 26) + 65);
                file << charTemp;
                if (j < arraySize - 1)
                    file << ' ';
            }
            file << endl;
        }
        file.close();
    }
    // ------------------------------------------
    void generateStrings(int testcasesNubmer, int arraySize)
    {
        srand(time(0));
        fstream file;
        file.open("Problem4-TestCases.txt", ios::app);
        for (int i = 0; i < testcasesNubmer; i++)
        {
            for (int j = 0; j < arraySize; j++)
            {
                char charTemp;
                for (int k = 0; k < 5; k++)
                {
                    charTemp = (char)((rand() % 26) + 65);
                    file << charTemp;
                }
                if (j < arraySize - 1)
                    file << ' ';
            }
            if (i < testcasesNubmer - 1)
                file << endl;
        }
        file.close();
    }
    // ------------------------------------------
    void generateTestCases(int testcasesNumber, int arraySize)
    {
        if (userChoice == Bucket)
        {
            generateIntegers(testcasesNumber, arraySize);
            generateFloats(testcasesNumber, arraySize);
            generateChars(testcasesNumber, arraySize);
        }
        else if ((userChoice == Count) || (userChoice == Radix))
        {
            testcasesNumber *= 4;
            generateIntegers(testcasesNumber, arraySize);
        }
        else
        {
            generateIntegers(testcasesNumber, arraySize);
            generateFloats(testcasesNumber, arraySize);
            generateChars(testcasesNumber, arraySize);
            generateStrings(testcasesNumber, arraySize);
        }
    }
    // ------------------------------------------
    void readFileTestCases(DynamicArray<string> &testcases)
    {
        fstream testCasesFile("Problem4-TestCases.txt");
        string line = "";
        while (getline(testCasesFile, line))
            testcases.push_back(line);
        testCasesFile.close();
    }
    // ------------------------------------------

    // * Converting Each Line in the file to an Array
    void lineToIntArray(DynamicArray<int> &arr, string line)
    {
        int pos = 0;
        while ((pos = line.find(' ')) != std::string::npos)
        {
            arr.push_back(stoi(line.substr(0, pos)));
            line.erase(0, pos + 1);
        }
        arr.push_back(stoi(line));
    }
    // ------------------------------------------
    void lineToFloatArray(DynamicArray<float> &arr, string line)
    {
        int pos = 0;
        while ((pos = line.find(' ')) != std::string::npos)
        {
            arr.push_back(stof(line.substr(0, pos)));
            line.erase(0, pos + 1);
        }
        arr.push_back(stof(line));
    }
    // ------------------------------------------
    void lineToCharArray(DynamicArray<char> &arr, string line)
    {
        for (int i = 0; i < line.size(); i++)
        {
            if (line[i] != ' ')
                arr.push_back(line[i]);
        }
    }
    // ------------------------------------------
    void lineToStringArray(DynamicArray<string> &arr, string line)
    {
        int pos = 0;
        while ((pos = line.find(' ')) != std::string::npos)
        {
            arr.push_back(line.substr(0, pos));
            line.erase(0, pos + 1);
        }
        arr.push_back(line);
    }
    // ------------------------------------------

    // * Sort the array depending on type & datatype
    void sortIt(DynamicArray<int> &arr)
    {
        cout << defaultfloat;
        cout << "Initial Data: ";
        arr.print();
        auto start = high_resolution_clock::now();
        switch (userChoice)
        {
        case Insertion:
            SortingAlgorithms<int>::insertionSort(arr);
            break;
        case Selection:
            SortingAlgorithms<int>::selectionSort(arr);
            break;
        case Bubble:
            SortingAlgorithms<int>::bubbleSort(arr);
            break;
        case Shell:
            SortingAlgorithms<int>::shellSort(arr);
            break;
        case Merge:
            SortingAlgorithms<int>::mergeSort(arr);
            break;
        case Quick:
            SortingAlgorithms<int>::quickSort(arr);
            break;
        case Count:
            SortingAlgorithms<int>::countSort(arr);
            break;
        case Radix:
            SortingAlgorithms<int>::radixSort(arr);
            break;
        case Bucket:
            SortingAlgorithms<int>::bucketSort(arr);
            break;
        }
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<nanoseconds>(stop - start);
        cout << "Sorted Data: ";
        arr.print();
        cout << "Sorting Time: " << fixed << setprecision(6) << (duration.count() / 1000000000.0) << " seconds" << endl;
    }
    // ------------------------------------------
    void sortIt(DynamicArray<float> &arr)
    {
        cout << defaultfloat;
        cout << "Initial Data: ";
        arr.print();
        auto start = high_resolution_clock::now();
        switch (userChoice)
        {
        case Insertion:
            SortingAlgorithms<float>::insertionSort(arr);
            break;
        case Selection:
            SortingAlgorithms<float>::selectionSort(arr);
            break;
        case Bubble:
            SortingAlgorithms<float>::bubbleSort(arr);
            break;
        case Shell:
            SortingAlgorithms<float>::shellSort(arr);
            break;
        case Merge:
            SortingAlgorithms<float>::mergeSort(arr);
            break;
        case Quick:
            SortingAlgorithms<float>::quickSort(arr);
            break;
        case Bucket:
            SortingAlgorithms<float>::bucketSort(arr);
            break;
        }
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<nanoseconds>(stop - start);
        cout << "Sorted Data: ";
        arr.print();
        cout << "Sorting Time: " << fixed << setprecision(6) << (duration.count() / 1000000000.0) << " seconds" << endl;
    }
    // ------------------------------------------
    void sortIt(DynamicArray<char> &arr)
    {
        cout << defaultfloat;
        cout << "Initial Data: ";
        arr.print();
        auto start = high_resolution_clock::now();
        switch (userChoice)
        {
        case Insertion:
            SortingAlgorithms<char>::insertionSort(arr);
            break;
        case Selection:
            SortingAlgorithms<char>::selectionSort(arr);
            break;
        case Bubble:
            SortingAlgorithms<char>::bubbleSort(arr);
            break;
        case Shell:
            SortingAlgorithms<char>::shellSort(arr);
            break;
        case Merge:
            SortingAlgorithms<char>::mergeSort(arr);
            break;
        case Quick:
            SortingAlgorithms<char>::quickSort(arr);
            break;
        case Bucket:
            SortingAlgorithms<char>::bucketSort(arr);
            break;
        }
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<nanoseconds>(stop - start);
        cout << "Sorted Data: ";
        arr.print();
        cout << "Sorting Time: " << fixed << setprecision(6) << (duration.count() / 1000000000.0) << " seconds" << endl;
    }
    // ------------------------------------------
    void sortIt(DynamicArray<string> &arr)
    {
        cout << defaultfloat;
        cout << "Initial Data: ";
        arr.print();
        auto start = high_resolution_clock::now();
        switch (userChoice)
        {
        case Insertion:
            SortingAlgorithms<string>::insertionSort(arr);
            break;
        case Selection:
            SortingAlgorithms<string>::selectionSort(arr);
            break;
        case Bubble:
            SortingAlgorithms<string>::bubbleSort(arr);
            break;
        case Shell:
            SortingAlgorithms<string>::shellSort(arr);
            break;
        case Merge:
            SortingAlgorithms<string>::mergeSort(arr);
            break;
        case Quick:
            SortingAlgorithms<string>::quickSort(arr);
            break;
        }
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<nanoseconds>(stop - start);
        cout << "Sorted Data: ";
        arr.print();
        cout << "Sorting Time: " << fixed << setprecision(6) << (duration.count() / 1000000000.0) << " seconds" << endl;
    }
    // ------------------------------------------

    // * Start the Program & Run testcases
    void runTestCases(int testcasesNumber, int arraySize)
    {
        DynamicArray<string> testcases;
        generateTestCases(testcasesNumber, arraySize);
        readFileTestCases(testcases);
        string line;

        // Count/Radix sort testcases
        if ((userChoice == Count) || (userChoice == Radix))
            testcasesNumber *= 4;

        // Integer testcases
        for (int i = 0; i < testcasesNumber; i++)
        {
            cout << "Testcase #" << i + 1 << endl;
            DynamicArray<int> intArray;
            line = testcases[i];
            lineToIntArray(intArray, line);
            sortIt(intArray);
            cout << endl;
        }

        // return if Count/Radix
        if ((userChoice == Count) || (userChoice == Radix))
            return;

        // Float testcases
        for (int i = testcasesNumber; i < (testcasesNumber * 2); i++)
        {
            cout << "Testcase #" << i + 1 << endl;
            DynamicArray<float> floatArray;
            line = testcases[i];
            lineToFloatArray(floatArray, line);
            sortIt(floatArray);
            cout << endl;
        }

        // Char testcases
        for (int i = (testcasesNumber * 2); i < (testcasesNumber * 3); i++)
        {
            cout << "Testcase #" << i + 1 << endl;
            DynamicArray<char> charArray;
            line = testcases[i];
            lineToCharArray(charArray, line);
            sortIt(charArray);
            cout << endl;
        }

        // String testcases
        if (userChoice != Bucket)
        {
            for (int i = (testcasesNumber * 3); i < (testcasesNumber * 4); i++)
            {
                cout << "Testcase #" << i + 1 << endl;
                DynamicArray<string> stringArray;
                line = testcases[i];
                lineToStringArray(stringArray, line);
                sortIt(stringArray);
                cout << endl;
            }
        }
    }
    // ------------------------------------------
    void run()
    {
        bool Continue = true;
        while (Continue)
        {
            mainMenu();
            setUserChoice();
            switch (userChoice)
            {
            case Exit:
                Continue = false;
                break;
            case Insertion:
            case Selection:
            case Bubble:
            case Shell:
            case Merge:
            case Quick:
            case Count:
            case Radix:
            case Bucket:
                sortingDisplay();
                runTestCases(5, 10);
                system("pause");
                break;
            }
        }
    }
    // ------------------------------------------
public:
    // ------------------------------------------
    void start() { run(); }
    // ------------------------------------------
};