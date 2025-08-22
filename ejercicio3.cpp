/*
 * Ejercicio 3 
 * Fatima Navarro - 24044
 * Microprocesadores
 */

#include <iostream>
#include <pthread.h>
#include <vector>
#include <string>
#include <sstream>
#include <chrono>

using namespace std;

struct InstructionData {
    string instruction;
    int threadId;
    string result;
    bool isValid;
};

// Convertir binario a decimal
int binaryToDecimal(const string& binary) {
    int decimal = 0;
    int power = 0;
    
    for (int i = binary.length() - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            decimal += (1 << power);
        }
        power++;
    }
    
    return decimal;
}

// Validar instrucción
bool validateInstruction(const string& instruction) {
    if (instruction.length() != 8) {
        return false;
    }
    
    for (char c : instruction) {
        if (c != '0' && c != '1') {
            return false;
        }
    }
    
    return true;
}

// Decodificar instrucción
string decodeInstruction(const string& instruction) {
    if (!validateInstruction(instruction)) {
        return "ERROR: Instruccion invalida";
    }
    
    // Extraer campos (3 bits opcode, 5 bits operando)
    string opcode = instruction.substr(0, 3);
    string operand = instruction.substr(3, 5);
    
    // Convertir a decimal
    int opcodeInt = binaryToDecimal(opcode);
    int operandInt = binaryToDecimal(operand);
    
    string result = "Instruccion: " + instruction + "\n";
    result += "Opcode: " + opcode + " (decimal: " + to_string(opcodeInt) + ")\n";
    result += "Operando: " + operand + " (decimal: " + to_string(operandInt) + ")\n";
    
    // Decodificar operación
    string operation;
    switch (opcodeInt) {
        case 0: operation = "NOP (No Operation)"; break;
        case 1: operation = "LOAD (Cargar)"; break;
        case 2: operation = "STORE (Almacenar)"; break;
        case 3: operation = "ADD (Sumar)"; break;
        case 4: operation = "SUB (Restar)"; break;
        case 5: operation = "MUL (Multiplicar)"; break;
        case 6: operation = "JMP (Saltar)"; break;
        case 7: operation = "HLT (Detener)"; break;
        default: operation = "UNKNOWN"; break;
    }
    
    result += "Operacion: " + operation;
    
    return result;
}

void* processInstruction(void* arg) {
    InstructionData* data = (InstructionData*)arg;
    
    cout << "Hilo " << data->threadId << " procesando: " << data->instruction << endl;
    
    data->result = decodeInstruction(data->instruction);
    data->isValid = data->result.find("ERROR") == string::npos;
    
    cout << "Hilo " << data->threadId << " completado" << endl;
    
    return nullptr;
}

vector<string> parseInstructions(const string& input) {
    vector<string> instructions;
    stringstream ss(input);
    string instruction;
    
    while (ss >> instruction) {
        instructions.push_back(instruction);
    }
    
    return instructions;
}

int main() {
    cout << "EJERCICIO III: COMPILADOR PARALELO\n";
    cout << "===================================\n";
    
    vector<string> instructions;
    string input;
    
    cout << "Formato: [3 bits opcode][5 bits operando]\n";
    cout << "Ejemplo: 00100101 11010011 01110001\n\n";
    
    cout << "Tabla de opcodes:\n";
    cout << "000=NOP, 001=LOAD, 010=STORE, 011=ADD\n";
    cout << "100=SUB, 101=MUL, 110=JMP, 111=HLT\n\n";
    
    cout << "Ingrese instrucciones separadas por espacios: ";
    cin.ignore();
    getline(cin, input);
    
    // Parsear instrucciones
    instructions = parseInstructions(input);
    
    if (instructions.empty()) {
        cout << "No se ingresaron instrucciones validas.\n";
        return 1;
    }
    
    int numInstructions = instructions.size();
    cout << "\nProcesando " << numInstructions << " instrucciones...\n";
    
    // Configurar hilos
    pthread_t* threads = new pthread_t[numInstructions];
    InstructionData* threadData = new InstructionData[numInstructions];
    
    auto start = chrono::high_resolution_clock::now();
    
    // Crear un hilo por instrucción
    for (int i = 0; i < numInstructions; i++) {
        threadData[i].instruction = instructions[i];
        threadData[i].threadId = i;
        threadData[i].isValid = false;
        
        pthread_create(&threads[i], nullptr, processInstruction, &threadData[i]);
    }
    
    // Esperar a que terminen todos los hilos
    for (int i = 0; i < numInstructions; i++) {
        pthread_join(threads[i], nullptr);
    }
    
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "\nRESULTADOS:\n";
    cout << "===========\n";
    
    // Mostrar resultados
    for (int i = 0; i < numInstructions; i++) {
        cout << "\nHilo " << i << ":\n";
        cout << threadData[i].result << "\n";
    }
    
    // Estadísticas
    int validCount = 0;
    for (int i = 0; i < numInstructions; i++) {
        if (threadData[i].isValid) validCount++;
    }
    
    cout << "\nESTADISTICAS:\n";
    cout << "Tiempo total: " << duration.count() << " microsegundos\n";
    cout << "Instrucciones validas: " << validCount << "/" << numInstructions << endl;
    cout << "Hilos utilizados: " << numInstructions << endl;
    
    // Comparación secuencial
    auto seqStart = chrono::high_resolution_clock::now();
    for (int i = 0; i < numInstructions; i++) {
        decodeInstruction(instructions[i]);
    }
    auto seqEnd = chrono::high_resolution_clock::now();
    auto seqDuration = chrono::duration_cast<chrono::microseconds>(seqEnd - seqStart);
    
    cout << "Tiempo secuencial: " << seqDuration.count() << " microsegundos\n";
    
    if (seqDuration.count() > 0) {
        double speedup = (double)seqDuration.count() / duration.count();
        cout << "Aceleracion: " << speedup << "x\n";
    }
    
    // Liberar memoria
    delete[] threads;
    delete[] threadData;
    
    return 0;
}

