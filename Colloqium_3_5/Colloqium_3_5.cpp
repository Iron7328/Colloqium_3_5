#include <iostream>
#include <Windows.h>
using namespace std;

class matrix
{
protected:
    int rows; // строки
    int columns; // столбцы
    double** data;

public:
    matrix() : rows(1), columns(1), data(nullptr) {}

    matrix(int r, int c) : rows(r), columns(c)
    {
        data = new double* [rows];
        
        for (int i = 0; i < rows; ++i)
        {
            data[i] = new double[columns];
            for (int j = 0; j < columns; ++j)
            {
                data[i][j] = 0;
            }
        }
    }

    void input()
    {
        cout << "Введите число строк в матрице: ";
        cin >> rows;
        cout << "Введите число столбцов в матрице: ";
        cin >> columns;

        if (data != nullptr)
        {
            for (int i = 0; i < rows; ++i)
            {
                delete[] data[i];
            }
        }

        data = new double* [rows];
        for (int i = 0; i < rows; ++i)
        {
            data[i] = new double[columns];
        }

        cout << "Введите элементы матрицы:\n";
        for (int i = 0; i < rows; ++i)
        {
            for (int j = 0; j < columns; ++j)
            {
                cin >> data[i][j];
            }
        }
    }

    void output()
    {
        if (data == nullptr || rows == 0 || columns == 0)
        {
            cout << "Матрица пуста!" << endl;
            return;
        }

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                cout << data[i][j] << " ";
            }
            cout << endl;
        }
    }

    matrix operator*(const matrix& other) const
    {
        if (columns != other.rows)
        {
            cout << "Ошибка! число столбцов первой матрицы не совпадает с числом строк второй!\n";
            return matrix();
        }

        matrix result(rows, other.columns);

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < other.columns; j++)
            {
                result.data[i][j] = 0;
                for (int k = 0; k < columns; k++)
                {
                    result.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }

    matrix& operator=(const matrix& other)
    {
        if (this == &other)
        {
            return *this;
        }

        if (data != nullptr)
        {
            for (int i = 0; i < rows; i++)
            {
                delete[] data[i];
            }
            delete[] data;
        }

        rows = other.rows;
        columns = other.columns;

        data = new double* [rows];
        for (int i = 0; i < rows; i++)
        {
            data[i] = new double[columns];
            for (int j = 0; j < columns; j++)
            {
                data[i][j] = other.data[i][j];
            }
        }

        return *this;
    }

    ~matrix()
    {
        if (data != nullptr)
        {
            for (int i = 0; i < rows; i++)
            {
                delete[] data[i];
            }
            delete[] data;
        }
    }

    matrix(const matrix& other) : rows(other.rows), columns(other.columns)
    {
        data = new double* [rows];
        for (int i = 0; i < rows; i++)
        {
            data[i] = new double[columns];
            for (int j = 0; j < columns; j++)
            {
                data[i][j] = other.data[i][j];
            }
        }
    }
};

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    matrix A, B, C;

    cout << "Матрица А:\n";
    A.input();

    cout << "Матрица B:\n";
    B.input();

    cout << "Матрица А:\n";
    A.output();

    cout << "Матрица B:\n";
    B.output();

    cout << "Матрица C = A * B\n";
    C = A * B;
    C.output();
}