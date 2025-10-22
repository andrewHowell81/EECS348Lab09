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
    return result;
}

int main() 
{
    string filename;
    cout << "Please enter your file name: ";
    cin >> filename;

    ifstream myfile(filename);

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

    cout << "Matrix 1:\n";
    printMatrix(matrix1);
    cout << "Matrix 2:\n";
    printMatrix(matrix2);

    cout << "Matrix 1 + Matrix 2:\n";
    printMatrix(addMatrix(matrix1,matrix2));

    cout << "Matrix 1 * Matrix 2:\n";
    printMatrix(multMatrix(matrix1,matrix2));

    return 0;
}