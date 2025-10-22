#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

int printMatrix(vector<vector<int>> matrix)
{
    int row = matrix.size();
    int col = matrix[0].size();

    for (int i=0;i<row;i++)
    {
        for (int j=0;j<col;j++)
        {
            cout << matrix[i][j] << "\t";
        }
        cout << "\n";
    }
    cout << "\n";
    return 0;
}

vector<vector<int>> addMatrix(vector<vector<int>> matrix1, vector<vector<int>> matrix2)
{
    int size1 = matrix1.size();
    int size2 = matrix2.size();
    vector<vector<int>> result;
    
    if (size1 == size2)
    {
        for (int i=0;i<size1;i++)
        {
            vector<int> row;
            for (int j=0;j<size1;j++)
            {
                row.push_back(matrix1[i][j]+matrix2[i][j]);
            }
            result.push_back(row);
        }
    }
    printMatrix(result);
    return result;
} 

vector<vector<int>>  multMatrix(vector<vector<int>> matrix1, vector<vector<int>> matrix2)
{
    int size1 = matrix1.size();
    int size2 = matrix2.size();
    vector<vector<int>> result;
    
    if (size1 == size2)
    {
        for (int i=0;i<size1;i++)
        {
            vector<int> row;
            for (int j=0;j<size1;j++)
            {
                int next = 0;
                for (int r = 0; r<size1;r++)
                {
                    next += matrix1[i][r] * matrix2[r][j];
                }
                row.push_back(next);
            }
            result.push_back(row);
        }
    }
    printMatrix(result);
    return result;
}

vector<int> getDiagonals(vector<vector<int>> matrix)
{
    int size = matrix.size();

    vector<int> result; 
    int sumMain = 0;
    int sumSec = 0;
    for (int i = 0; i<size; i++)
    {
        sumMain += matrix[i][i];
        sumSec += matrix[i][size-i-1];
    }
    result.push_back(sumMain);
    result.push_back(sumSec);
    cout << "Main: " << result[0] << "\n"; 
    cout << "Secondary: " << result[1] << "\n";
    return result;
}

vector<vector<int>> swapRow(vector<vector<int>> matrix, int row1, int row2)
{
    vector<vector<int>> result;
    int size = matrix.size();
    for (int i=0; i<size; i++)
    {
        vector<int> row;
        for(int j=0; j<size; j++)
        {
            if (i == row1)
            {
                row.push_back(matrix[row2][j]);
            }
            else if (i == row2)
            {
                row.push_back(matrix[row1][j]);
            }
            else
            {
                row.push_back(matrix[i][j]);
            }
        } 
        result.push_back(row);
    }
    printMatrix(result);
    return result;
}

vector<vector<int>> swapCol(vector<vector<int>> matrix, int col1, int col2)
{
    vector<vector<int>> result;
    int size = matrix.size();
    for (int i=0; i<size; i++)
    {
        vector<int> row;
        for(int j=0; j<size; j++)
        {
            if (j == col1)
            {
                row.push_back(matrix[i][col2]);
            }
            else if (j == col2)
            {
                row.push_back(matrix[i][col1]);
            }
            else
            {
                row.push_back(matrix[i][j]);
            }
        } 
        result.push_back(row);
    }
    printMatrix(result);
    return result;
}

vector<vector<int>> updateMatrix(vector<vector<int>> matrix, int row, int col, int val)
{
    int size = matrix.size();
    if (row<size && col<size)
    {
        matrix[row][col] = val;
    }
    printMatrix(matrix);
    return matrix;
}

int main() 
{
    string filename;
    cout << "Please enter your file name: ";
    cin >> filename;

    ifstream myfile(filename);

    if (myfile.is_open()){
        int n;
        myfile >> n;
        vector<vector<int>> matrix1;
        for (int i=0; i<n; i++)
        {
            vector<int> row;
            for(int j=0; j<n; j++)
            {
                int next;
                myfile >> next;
                row.push_back(next);
            } 
            matrix1.push_back(row);
        }

        vector<vector<int>> matrix2;
        for (int i=0; i<n; i++)
        {
            vector<int> row;
            for(int j=0; j<n; j++)
            {
                int next;
                myfile >> next;
                row.push_back(next);
            } 
            matrix2.push_back(row);
        }
    }
    else
    {
        cout << "File not found: exiting...\n";
        return 0;
    }

    while (1)
    {
        cout << "Your matrices are: ";
        cout << "Matrix 1:\n";
        printMatrix(matrix1);
        cout << "Matrix 2:\n";
        printMatrix(matrix2);
        cout << "Enter a number for the command you wish to execute\n";
        cout << "1: Matrix 1 + Matrix 2\n";
        cout << "2: Matrix 1 * Matrix 2\n";
        cout << "3: Calculate Matrix diagonals\n";
        cout << "4: Swap Matrix rows\n";
        cout << "5: Swap Matrix Columns\n";
        cout << "6: Update a Matrix\n";
        cout << "7: quit\n";
        cout << "Column: ";
        int userInput;
        cin >> userInput;
    }

    cout << "Matrix 1 + Matrix 2:\n";
    addMatrix(matrix1,matrix2);

    cout << "Matrix 1 * Matrix 2:\n";
    multMatrix(matrix1,matrix2);

    cout << "Matrix diagonals:\n";
    getDiagonals(matrix1);

    cout << "Swap Rows:\n";
    swapRow(matrix1, 1, 2);

    cout << "Swap Columns:\n";
    swapCol(matrix1, 1, 2);

    cout << "Update Matrix:\n";
    updateMatrix(matrix1,0,0,67);

    return 0;
}