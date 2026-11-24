#include <iostream>
using namespace std;

int main() {

	int n, m;
	cout << "Введите размер строки";
	cin >> n;
	cout << "Введите размер столбцов";
	cin >> m;

	int** matrix = new int* [n];
	for (int i = 0;i < n;i++) {
		matrix[i] = new int[m];
	}

	cout << "Введите матрицу";
	for (int i = 0;i < n;i++) {
		for (int j = 0;j < m;j++) {
			cin >> matrix[i][j];
		}
	}

	for (int i = 0;i < n;i++) {
		swap(matrix[i][0], matrix[i][1]);
	}

	cout << "Введите матрицу";
	for (int i = 0;i < n;i++) {
		for (int j = 0;j < m;j++) {
			cout << matrix[i][j];
		}
		cout << endl;

	}
	for (int i = 0;i < n;i++) {
		delete[] matrix[i];
	}
	delete[] matrix;
	return 0;
}



