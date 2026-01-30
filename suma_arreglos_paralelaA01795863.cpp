// suma_arreglos_paralelaA01795863.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.

// Programa que realiza la suma de dos arreglos en paralelo utilizando OpenMP

#include <iostream>     // Entrada y salida estándar
#include <vector>       // Uso de arreglos dinámicos (std::vector)
#include <random>       // Generación de números aleatorios modernos
#include <iomanip>      // Formato de salida (setw)
#include <ctime>        // Semilla basada en tiempo
#include <omp.h>        // Librería OpenMP
#include <algorithm>   // std::min

constexpr std::size_t N = 1000;     // Cantidad de elementos en los arreglos
constexpr std::size_t CHUNK = 100;  // Tamaño de "pedazos" para cada hilo (schedule)
constexpr std::size_t MOSTRAR = 20; // Cantidad de elementos a imprimir para verificar

// Prototipo de la función que imprime los arreglos
void imprimeArreglo(const std::vector<int>& arreglo, std::size_t cuantos);

int main()
{
    std::cout << "Suma de arreglos en paralelo usando OpenMP\n";

    // Validación del tamaño del chunk para evitar valores inválidos
    const int chunk = (CHUNK <= 0 ? 1 : CHUNK);

    // Declaración de los arreglos dinámicos
    // a y b: arreglos de entrada
    // c: arreglo resultado de la suma
    std::vector<int> a(static_cast<std::size_t>(N));
    std::vector<int> b(static_cast<std::size_t>(N));
    std::vector<int> c(static_cast<std::size_t>(N), 0);

    // Inicialización del generador de números aleatorios
    // Se utiliza una semilla basada en el tiempo actual
    std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
    std::uniform_int_distribution<int> dist(0, 1000);

    // Asignación de valores a los arreglos a y b
    // Cada posición se llena con un valor calculado a partir de un número aleatorio
    for (int i = 0; i < N; ++i) {
        int r = dist(rng);
        a[static_cast<std::size_t>(i)] = i * r;         // ejemplo: i * [0..1000]
        b[static_cast<std::size_t>(i)] = (i * 2) * r;   // ejemplo: (i*2) * [0..1000]
    }

    // Verificación de si OpenMP está habilitado
#ifdef _OPENMP
    int threads = omp_get_max_threads();
    std::cout << "OpenMP habilitado. Threads disponibles: " << threads << "\n";
#else
    std::cout << "OpenMP no habilitado. El bucle se ejecutará en un solo hilo.\n";
#endif
    // Variable para medir el tiempo de ejecución
    double t0;


#ifdef _OPENMP
    // Inicio del conteo de tiempo usando OpenMP
    t0 = omp_get_wtime();
#else
    // Alternativa sin OpenMP usando reloj del sistema
    auto sys_t0 = std::chrono::steady_clock::now();
#endif

    // Bucle paralelo con OpenMP
    // * parallel for: paraleliza el ciclo
    // * schedule(static, chunk): divide el trabajo en bloques estáticos
    // * shared(a, b, c): arreglos compartidos entre los hilos

#pragma omp parallel for schedule(static, chunk) shared(a, b, c)
    for (int i = 0; i < N; ++i) {
        // Cada hilo suma elementos independientes del arreglo
        c[static_cast<std::size_t>(i)] = a[static_cast<std::size_t>(i)] + b[static_cast<std::size_t>(i)];
    }

#ifdef _OPENMP 
    // Fin del conteo de tiempo usando OpenMP
    double t1 = omp_get_wtime();
    std::cout << "Tiempo de suma: " << (t1 - t0) << " segundos\n";
#else
    // Fin del conteo de tiempo usando reloj del sistema
    auto sys_t1 = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = sys_t1 - sys_t0;
    std::cout << "Tiempo de suma: " << elapsed.count() << " segundos\n";
#endif

    // Impresión de una parte de los arreglos para verificar resultados
    std::cout << "Arreglo A (primeros " << MOSTRAR << "):\n";
    imprimeArreglo(a, MOSTRAR);

    std::cout << "\nArreglo B (primeros " << MOSTRAR << "):\n";
    imprimeArreglo(b, MOSTRAR);

    std::cout << "\nArreglo C = A + B (primeros " << MOSTRAR << "):\n";
    imprimeArreglo(c, MOSTRAR);

    return 0;
}

// Función que imprime los primeros elementos de un arreglo
void imprimeArreglo(const std::vector<int>& arreglo, std::size_t cuantos) {
    // Se determina el límite para evitar accesos fuera del arreglo
    std::size_t limite = std::min(cuantos, arreglo.size());

    // Impresión de los elementos
    for (std::size_t i = 0; i < limite; ++i) {
        std::cout << std::setw(10) << arreglo[i] << " ";
    }
    std::cout << "\n";
}

// Ejecutar programa: Ctrl + F5 o menú Depurar > Iniciar sin depurar
// Depurar programa: F5 o menú Depurar > Iniciar depuración

// Sugerencias para primeros pasos: 1. Use la ventana del Explorador de soluciones para agregar y administrar archivos
//   2. Use la ventana de Team Explorer para conectar con el control de código fuente
//   3. Use la ventana de salida para ver la salida de compilación y otros mensajes
//   4. Use la ventana Lista de errores para ver los errores
//   5. Vaya a Proyecto > Agregar nuevo elemento para crear nuevos archivos de código, o a Proyecto > Agregar elemento existente para agregar archivos de código existentes al proyecto
//   6. En el futuro, para volver a abrir este proyecto, vaya a Archivo > Abrir > Proyecto y seleccione el archivo .sln
