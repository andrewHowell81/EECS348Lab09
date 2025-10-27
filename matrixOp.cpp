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

vector<vector<int>> swapCol(vector<vector<int>> &matrix, int col1, int col2)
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

vector<vector<int>>* updateMatrix(vector<vector<int>>* matrix, int row, int col, int val)
{
    int size = (*matrix).size();
    if (row<size && col<size)
    {
        (*matrix)[row][col] = val;
    }
    printMatrix(*matrix);
    return matrix;
}

vector<vector<int>>* getMatrix(vector<vector<int>>* matrix1, vector<vector<int>>* matrix2)
{
    int userInput;
    vector<vector<int>>* matrixPtr;
    cout << "Enter the matrix you would like to edit: \n";
    cout << "Matrix: ";
    cin >> userInput;
    switch (userInput)
    {
        case 1:
            matrixPtr = matrix1;
            break;
        case 2:
            matrixPtr = matrix2;
            break;
        default:
            cout << "Unexpected input, enter a 1 or 2\n";
            return getMatrix(matrix1,matrix2);
            break;
    }
    return matrixPtr;
}

int main() 
{
    string filename;
    cout << "Please enter your file name: ";
    cin >> filename;

    ifstream myfile(filename);
    vector<vector<int>> matrix1;
    vector<vector<int>> matrix2;

    if (myfile.is_open()){
        int n;
        myfile >> n;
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
        cout << "Your matrices are: \n";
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
        cout << "7: Exit\n";
        cout << "Command: ";

        int userInput;
        int n;
        cin >> userInput;
        switch(userInput) {
            vector<vector<int>>* matrixPtr;
            case 1:
                cout << "Matrix 1 + Matrix 2:\n";
                addMatrix(matrix1,matrix2);
                break;
            case 2:
                cout << "Matrix 1 * Matrix 2:\n";
                multMatrix(matrix1,matrix2);
                break;
            case 3: 
                cout << "Matrix diagonals:\n";
                getDiagonals(matrix1);
                break;
            case 4: 
                int row1;
                int row2;
                cout << "Swap Rows:\n";
                matrixPtr = getMatrix(&matrix1, &matrix2);
                cout << "Enter the two rows you would like to swap: \n";
                cout << "row 1: ";
                cin >> row1;
                cout << "row 2: ";
                cin >> row2;
                n = (*matrixPtr).size();
                if (row1<n && row2<n)
                {
                    *matrixPtr = swapRow(*matrixPtr, row1, row2);
                }
                else{
                    cout << "Invalid row numbers\n";
                }
                break;
            case 5:
                int col1;
                int col2;
                cout << "Swap Columns:\n";
                matrixPtr = getMatrix(&matrix1, &matrix2);
                cout << "Enter the two rows you would like to swap: \n";
                cout << "col 1: ";
                cin >> col1;
                cout << "col 2: ";
                cin >> col2;
                n = (*matrixPtr).size();
                if (col1<n && col2<n)
                {
                    *matrixPtr = swapCol(*matrixPtr, col1, col2);
                }
                else{
                    cout << "Invalid col numbers\n";
                }
                break;
            case 6: 
                int r;
                int c;
                int val;
                cout << "Update Matrix:\n";
                matrixPtr = getMatrix(&matrix1, &matrix2);
                cout << "Enter the row and column to change:\n";
                cout << "row: ";
                cin >> r;
                cout << "column: ";
                cin >> c;
                cout << "new value:";
                cin >> val;
                if (r<n && c<n)
                {
                    updateMatrix(matrixPtr,r,c,val);
                }
                break;
            case 7: 
                cout << "Exiting...\n";
                return 0;
            default:
                cout << "Please enter a value between 1 and 7";
        }
        cout << "-------------------------------\n";
    }
}