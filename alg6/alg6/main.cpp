#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>

using namespace std;

bool isSorted(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) return false;
    }
    return true;
}


void loadArrayFromFile(int arr[], string filename) {
    ifstream file(filename);
    if (!file.is_open()) return;
    int size;
    file >> size;
    for (int i = 0; i < size; i++) {
        file >> arr[i];
    }
    file.close();
}


void bitwiseSortRec(int arr[], int l, int r, int k) {
    
    if (l >= r || k < 0) return;

    int i = l;
    int j = r;

  
    while (i <= j) {
      
        while (i <= j && ((arr[i] >> k) & 1) == 0) i++;

        
        while (i <= j && ((arr[j] >> k) & 1) == 1) j--;

        
        if (i < j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    
    bitwiseSortRec(arr, l, j, k - 1);

 
    bitwiseSortRec(arr, i, r, k - 1);
}


void bitwiseSort(int arr[], int n) {
    if (n <= 1) return;

    int maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxVal) maxVal = arr[i];
    }
    if (maxVal <= 0) return;

    int k = 0;
    while ((maxVal >> k) > 1) k++; 

    bitwiseSortRec(arr, 0, n - 1, k);
}


double getAverageTime(int size, string filename, int offset) {
    int* workArr = new int[size];
    double totalTime = 0.0;

    

    for (int run = 1; run <= 3; run++) {



   
        loadArrayFromFile(workArr, filename);

      
        for (int i = 0; i < size; i++) {
            workArr[i] = workArr[i] + offset;
        }

        auto start = chrono::high_resolution_clock::now();

        
        bitwiseSort(workArr, size);

        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double, milli> elapsed = end - start;
        totalTime += elapsed.count();
    }


    for (int i = 0; i < size; i++) {
        workArr[i] = workArr[i] - offset;
    }

   
    if (!isSorted(workArr, size)) {
        cout << "ОШИБКА СОРТИРОВКИ В ФАЙЛЕ " << filename << "!" << endl;
    }

    delete[] workArr;
    return totalTime / 3.0;
}


int main() {
    int sizes[] = { 10000, 100000, 1000000 };
    int mins[] = { -10, -1000, -100000 };
    int maxs[] = { 10, 1000, 100000 };

    cout << "Размер\t| Диапазон\t\t| Среднее время (мс)" << endl;
    cout << "-----------------------------------------------------------------" << endl;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int currentSize = sizes[i];
            int currentMin = mins[j];
            int currentMax = maxs[j];

            string filename = "array_" + to_string(currentSize) + "_" +
                to_string(currentMin) + "_" +
                to_string(currentMax) + ".txt";

            ifstream check(filename);
            if (!check) {
                cout << "ОШИБКА: Нет файла " << filename << endl;
                return 1;
            }
            check.close();

            
            int offset = -currentMin;

            double avgTime = getAverageTime(currentSize, filename, offset);
           

            cout << currentSize << "\t| [" << currentMin << "; " << currentMax << "]\t\t| "
                << fixed << setprecision(4) << avgTime << endl;
        }
    }

    return 0;
}