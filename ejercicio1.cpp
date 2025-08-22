/*
 * Ejercicio 1 - Multiplicacion de matrices
 * Fatima Navarro - 24044
 * Microprocesadores
 */

#include <iostream>
#include <pthread.h>
#include <random>
#include <chrono>
#include <iomanip>

using namespace std;

struct MatrixMultiplyData {
    double** matA;
    double** matB;
    double** result;
    int size;
    int startRow;
    int endRow;
    int threadId;
};

void* multiplyMatrixRows(void* arg) {
    MatrixMultiplyData* data = (MatrixMultiplyData*)arg;
    
    cout << "Hilo " << data->threadId << " procesando filas " 
         << data->startRow << " a " << data->endRow << endl;
    
    // Multiplicar las filas asignadas a este hilo
    for (int i = data->startRow; i <= data->endRow; i++) {
        for (int j = 0; j < data->size; j++) {
            data->result[i][j] = 0;
            for (int k = 0; k < data->size; k++) {
                data->result[i][j] += data->matA[i][k] * data->matB[k][j];
            }
        }
    }
    
    // Imprimir resultados de las filas procesadas por este hilo
    cout << "\nResultados del Hilo " << data->threadId << ":\n";
    for (int i = data->startRow; i <= data->endRow && i < data->startRow + 3; i++) {
        cout << "Fila " << i << ": ";
        for (int j = 0; j < min(5, data->size); j++) {
            cout << fixed << setprecision(2) << data->result[i][j] << " ";
        }
        if (data->size > 5) cout << "...";
        cout << endl;
    }
    
    return nullptr;
}

double** createMatrix(int size) {
    double** matrix = new double*[size];
    for (int i = 0; i < size; i++) {
        matrix[i] = new double[size];
    }
    return matrix;
}

void deleteMatrix(double** matrix, int size) {
    for (int i = 0; i < size; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

void fillMatrixRandom(double** matrix, int size) {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> dis(1.0, 10.0);
    
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = dis(gen);
        }
    }
}

int main() {
    cout << "EJERCICIO I: MULTIPLICACION DE MATRICES";
    cout << "========================================";
    
    const int SIZE = 500;
    const int NUM_THREADS = 4;
    
    cout << "Tamaño de matrices: " << SIZE << "x" << SIZE << endl;
    cout << "Numero de hilos: " << NUM_THREADS << endl;
    
    // Crear matrices
    cout << "\nCreando matrices...\n";
    double** matA = createMatrix(SIZE);
    double** matB = createMatrix(SIZE);
    double** result = createMatrix(SIZE);
    
    // Llenar matrices con valores aleatorios
    cout << "Generando valores aleatorios...\n";
    fillMatrixRandom(matA, SIZE);
    fillMatrixRandom(matB, SIZE);
    
    // Configurar hilos
    pthread_t threads[NUM_THREADS];
    MatrixMultiplyData threadData[NUM_THREADS];
    int rowsPerThread = SIZE / NUM_THREADS;
    
    cout << "\nIniciando multiplicacion paralela...\n";
    auto start = chrono::high_resolution_clock::now();
    
    // Crear hilos
    for (int t = 0; t < NUM_THREADS; t++) {
        threadData[t].matA = matA;
        threadData[t].matB = matB;
        threadData[t].result = result;
        threadData[t].size = SIZE;
        threadData[t].startRow = t * rowsPerThread;
        threadData[t].endRow = (t == NUM_THREADS - 1) ? SIZE - 1 : (t + 1) * rowsPerThread - 1;
        threadData[t].threadId = t;
        
        pthread_create(&threads[t], nullptr, multiplyMatrixRows, &threadData[t]);
    }
    
    // Esperar a que terminen todos los hilos
    for (int t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], nullptr);
    }
    
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    
    cout << "\nMultiplicacion completada en " << duration.count() << " ms\n";
    
    // Verificar elemento [0][0] manualmente
    cout << "\nVerificacion del elemento [0][0]:\n";
    double check = 0;
    for (int k = 0; k < SIZE; k++) {
        check += matA[0][k] * matB[k][0];
    }
    cout << "Calculado manualmente: " << fixed << setprecision(6) << check << endl;
    cout << "Resultado del hilo: " << fixed << setprecision(6) << result[0][0] << endl;
    cout << "Diferencia: " << abs(check - result[0][0]) << endl;
    
    // Liberar memoria
    deleteMatrix(matA, SIZE);
    deleteMatrix(matB, SIZE);
    deleteMatrix(result, SIZE);
    
    return 0;
}

