#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include "./foldercreater/foldercreater.h"
#include <ctime>

using namespace std;

long double** read_matrix(string file_path, int size) {
    cout << "try open " << file_path << endl;
    ifstream fin(file_path.c_str());  // Convert string to const char*
    if (!fin.is_open()) {
        cout << "file matrix did not open" << endl;
        return NULL;
    }
    long double** matrix = new long double* [size];

    for (int i = 0; i < size; i++) {
        matrix[i] = new long double[size];
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            fin >> matrix[i][j];
        }
    }
    fin.close();

    return matrix;
}

long double* read_vector(string file_path, int size) {
    cout << "try open " << file_path << endl;
    ifstream fin(file_path.c_str());  // Convert string to const char*
    if (!fin.is_open()) {
        cout << "file vector did not open" << endl;
        return NULL;
    }
    long double* vector = new long double[size];

    for (int i = 0; i < size; i++) {
        fin >> vector[i];
    }
    fin.close();

    return vector;
}

long double** generate_matrix(int size) {
    long double** matrix = new long double* [size];
    for (int i = 0; i < size; i++) {
        matrix[i] = new long double[size];
    }
    srand(time(NULL));  // Use time instead of GetTickCount

    for (int i = 0; i < size; i++) {
        for (int j = i; j < size; j++) {
            double random = ((double)rand() / RAND_MAX);
            if (i != j) {
                matrix[i][j] = -random;
                matrix[j][i] = -random;
            }
            else {
                matrix[i][j] = (random + 0.5) * 10000;
            }
        }
    }
    return matrix;
}

long double* generate_vector(long double** matrix, int size) {
    long double* vector = new long double[size];

    for (int i = 0; i < size; i++) {
        long double sum = 0;
        for (int j = 0; j < size; j++) {
            sum += matrix[i][j];
        }
        vector[i] = sum;
    }
    return vector;
}

void out_matrix(string file_path, string filename, long double** matrix, int size) {
    ofstream fout;

    cout << "Save matrix to " << file_path + filename << endl;

    fout.open((file_path + filename).c_str());  // Convert string to const char*

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            fout << matrix[i][j] << " ";
        }
    }

    fout.close();
}

void out_vector(string file_path, string filename, long double* vector, int size) {
    ofstream fout;

    cout << "Save vector to " << file_path + filename << endl;

    fout.open((file_path + filename).c_str());  // Convert string to const char*

    for (int i = 0; i < size; i++) {
        fout << vector[i] << " ";
    }

    fout.close();
}

// Helper function to convert int to string (for older C++ standards)
string int_to_string(int value) {
    char buffer[20];
    snprintf(buffer, sizeof(buffer), "%d", value);
    return string(buffer);
}

void division_matrix(string file_path, long double** matrix, int matrix_size, int division_number) {
    if (division_number == 0) {
        return;
    }
    
    ofstream fout;
    int div = matrix_size / division_number;

    for (int k = 0; k < division_number; k++) {
        fout.open((file_path + int_to_string(k) + ".dat").c_str());
        for (int i = 0; i < div; i++) {
            for (int j = 0; j < matrix_size; j++) {
                fout << matrix[i + div * k][j] << " ";
            }
        }
        fout.close();
    }
}

void division_vector(string file_path, long double* vector, int vector_size, int division_number) {
    if (division_number == 0) {
        return;
    }
    
    ofstream fout;
    int div = vector_size / division_number;
    for (int k = 0; k < division_number; k++) {
        fout.open((file_path + int_to_string(k) + ".dat").c_str());
        for (int i = 0; i < div; i++) {
            fout << vector[i + div * k] << " ";
        }
        fout.close();
    }
}

void print_vector(long double* vector, int size) {
    for (int i = 0; i < size; i++) {
        cout << vector[i] << " ";
    }
    cout << endl;
}

void print(long double** matrix, long double* vector, int size) {
    cout << "--------------matrix--------------" << endl;
    for (int i = 0; i < size; i++) {
        print_vector(matrix[i], size);
    }
    cout << "--------------vector--------------" << endl;
    print_vector(vector, size);
}

int divide(string filepath, long double** matrix, long double* vector, int size, int dividers_number) {
    if (size % dividers_number != 0) {
        return -1;
    }

    string dir_matrix = filepath + "matrix/";
    string dir_vector = filepath + "vector/";
    create_folder(dir_matrix.c_str());
    create_folder(dir_vector.c_str());

    division_vector(dir_vector, vector, size, dividers_number);
    division_matrix(dir_matrix, matrix, size, dividers_number);
    return 0;
}

int main(int argc, char** argv) {
    int size = 10;
    int dividers_number = 1;

    if (argc >= 2) {
        size = atoi(argv[1]);
    }
    if (argc >= 3) {
        dividers_number = atoi(argv[2]);
    }

    // Validate input
    if (size <= 0) {
        cout << "Error: size must be a positive integer" << endl;
        return -1;
    }
    if (dividers_number <= 0) {
        cout << "Error: dividers_number must be a positive integer" << endl;
        return -1;
    }

    long double** matrix;
    long double* vector;

    string dir = int_to_string(size) + "_" + int_to_string(dividers_number);
    create_folder(dir.c_str());

    string filepath = dir + "/";
    string filename_matrix = "m.dat";
    string filename_vector = "v.dat";

    cout << "filename_matrix: " << filepath + filename_matrix << endl;
    cout << "filename_vector: " << filepath + filename_vector << endl;

    //generate
    matrix = generate_matrix(size);
    vector = generate_vector(matrix, size);

    //write to file
    out_matrix(filepath, filename_matrix, matrix, size);
    out_vector(filepath, filename_vector, vector, size);

    //read from file
    matrix = read_matrix(filepath + filename_matrix, size);
    vector = read_vector(filepath + filename_vector, size);
    if (matrix == NULL || vector == NULL) {
        return -1;
    }

    //divide to directions
    if (divide(filepath, matrix, vector, size, dividers_number) == -1) {
        cout << "can't split! size(" << size << ") % dividers_number(" << dividers_number
            << ") = " << size % dividers_number << endl;
        return -2;
    }

    //print to console
    //print(matrix, vector, size);

    for (int i = 0; i < size; i++) {
        delete[] matrix[i];
    }
    delete[] vector;
    delete[] matrix;

    return 0;
}