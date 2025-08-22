/*
 * Ejercicio 2
 * Fatima Navarro - 24044
 * Microprocesadores
 */

#include <iostream>
#include <pthread.h>
#include <random>
#include <chrono>
#include <climits>

using namespace std;

struct MaxFinderData {
    int* array;
    int startIndex;
    int endIndex;
    int localMax;
    int threadId;
};

void* findLocalMax(void* arg) {
    MaxFinderData* data = (MaxFinderData*)arg;
    
    data->localMax = INT_MIN;
    
    cout << "Hilo " << data->threadId << " procesando indices [" 
         << data->startIndex << " - " << data->endIndex << "]" << endl;
    
    // Buscar el máximo en el rango asignado
    for (int i = data->startIndex; i <= data->endIndex; i++) {
        if (data->array[i] > data->localMax) {
            data->localMax = data->array[i];
        }
    }
    
    cout << "Hilo " << data->threadId << " encontro maximo local: " 
         << data->localMax << endl;
    
    return nullptr;
}

void validateInput(int& arraySize, int& numThreads) {
    bool validInput = false;
    
    do {
        cout << "Ingrese el tamaño del arreglo: ";
        cin >> arraySize;
        cout << "Ingrese la cantidad de hilos: ";
        cin >> numThreads;
        
        if (arraySize <= 0) {
            cout << "Error: El tamaño del arreglo debe ser positivo.\n";
        } else if (numThreads <= 0) {
            cout << "Error: La cantidad de hilos debe ser positiva.\n";
        } else if (arraySize <= numThreads) {
            cout << "Error: El tamaño del arreglo (" << arraySize 
                 << ") debe ser mayor a la cantidad de hilos (" << numThreads << ").\n";
        } else {
            validInput = true;
        }
        
        if (!validInput) {
            cout << "Intente nuevamente.\n\n";
        }
        
    } while (!validInput);
}

int main() {
    cout << "EJERCICIO II: CALCULO PARALELO\n";
    cout << "===============================\n";
    
    int arraySize, numThreads;
    
    // Validar entrada
    validateInput(arraySize, numThreads);
    
    // Crear arreglo dinámico
    cout << "\nCreando arreglo de " << arraySize << " elementos...\n";
    int* array = new int[arraySize];
    
    // Llenar con números aleatorios
    cout << "Generando numeros aleatorios (1 - 1,000,000)...\n";
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dis(1, 1000000);
    
    for (int i = 0; i < arraySize; i++) {
        array[i] = dis(gen);
    }
    
    // Mostrar algunos elementos
    cout << "Primeros 10 elementos: ";
    for (int i = 0; i < min(10, arraySize); i++) {
        cout << array[i] << " ";
    }
    cout << endl;
    
    // Calcular distribución de trabajo
    int elementsPerThread = arraySize / numThreads;
    int remainder = arraySize % numThreads;
    
    cout << "\nDistribucion de trabajo:\n";
    cout << "Elementos por hilo (base): " << elementsPerThread << endl;
    cout << "Elementos restantes: " << remainder << endl;
    
    // Configurar hilos
    pthread_t* threads = new pthread_t[numThreads];
    MaxFinderData* threadData = new MaxFinderData[numThreads];
    
    cout << "\nIniciando busqueda paralela...\n";
    auto start = chrono::high_resolution_clock::now();
    
    // Crear hilos y distribuir trabajo
    int currentIndex = 0;
    for (int t = 0; t < numThreads; t++) {
        threadData[t].array = array;
        threadData[t].startIndex = currentIndex;
        threadData[t].endIndex = currentIndex + elementsPerThread - 1;
        
        // Distribuir elementos restantes
        if (t < remainder) {
            threadData[t].endIndex++;
        }
        
        threadData[t].threadId = t;
        currentIndex = threadData[t].endIndex + 1;
        
        pthread_create(&threads[t], nullptr, findLocalMax, &threadData[t]);
    }
    
    // Esperar y recopilar resultados
    int globalMax = INT_MIN;
    int winnerThread = -1;
    
    for (int t = 0; t < numThreads; t++) {
        pthread_join(threads[t], nullptr);
        if (threadData[t].localMax > globalMax) {
            globalMax = threadData[t].localMax;
            winnerThread = t;
        }
    }
    
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    
    // Mostrar resultados
    cout << "\nRESULTADO FINAL:\n";
    cout << "Maximo global: " << globalMax << endl;
    cout << "Encontrado por hilo: " << winnerThread << endl;
    cout << "Tiempo de procesamiento: " << duration.count() << " microsegundos\n";
    
    // Verificación secuencial
    cout << "\nVerificacion secuencial...\n";
    auto seqStart = chrono::high_resolution_clock::now();
    int seqMax = INT_MIN;
    for (int i = 0; i < arraySize; i++) {
        if (array[i] > seqMax) {
            seqMax = array[i];
        }
    }
    auto seqEnd = chrono::high_resolution_clock::now();
    auto seqDuration = chrono::duration_cast<chrono::microseconds>(seqEnd - seqStart);
    
    cout << "Maximo secuencial: " << seqMax << endl;
    cout << "Tiempo secuencial: " << seqDuration.count() << " microsegundos\n";
    cout << "Resultados coinciden: " << (globalMax == seqMax ? "SI" : "NO") << endl;
    
    if (seqDuration.count() > 0) {
        double speedup = (double)seqDuration.count() / duration.count();
        cout << "Aceleracion: " << speedup << "x\n";
    }
    
    // Liberar memoria
    delete[] array;
    delete[] threads;
    delete[] threadData;
    
    return 0;
}


