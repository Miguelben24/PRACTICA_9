// main.cpp — Práctica 09 BST | UNA-PUNO 2025
// Actividades 8-13 (incluye benchmark al final)
#include "ArbolAcademico.hpp"
#include <chrono>
#include <random>
#include <algorithm>

using namespace una_puno;
using Clock = std::chrono::high_resolution_clock;

// ════════════════════════════════════════════════════════════════════════
// BENCHMARK — Actividad 13
// ════════════════════════════════════════════════════════════════════════
std::vector<Estudiante> generarDatos(int n) {
    std::mt19937 rng(42);
    std::uniform_int_distribution<int>   distCod(20000000, 29999999);
    std::uniform_real_distribution<float> distPPA(8.0f, 20.0f);

    std::vector<int> codigos;
    codigos.reserve(n * 2);
    while ((int)codigos.size() < n * 2)
        codigos.push_back(distCod(rng));

    std::sort(codigos.begin(), codigos.end());
    codigos.erase(std::unique(codigos.begin(), codigos.end()), codigos.end());
    codigos.resize(n);
    std::shuffle(codigos.begin(), codigos.end(), rng);

    std::vector<Estudiante> datos;
    datos.reserve(n);
    for (int i = 0; i < n; i++)
        datos.emplace_back(codigos[i], "Estudiante_" + std::to_string(i),
                           "Ingenieria", 8.0f + distPPA(rng) * 0.5f,
                           100, EstadoAcademico::ACTIVO, "2024-I");
    return datos;
}

void benchmark(int n) {
    auto datos     = generarDatos(n);
    int buscarCod  = datos[n / 2].codigo;

    ArbolAcademico arbol;
    auto t0 = Clock::now();
    for (auto& e : datos) arbol.insertar(e);
    auto t1 = Clock::now();
    double ms_ins = std::chrono::duration<double, std::milli>(t1 - t0).count();

    auto t2 = Clock::now();
    arbol.buscar(buscarCod);
    auto t3 = Clock::now();
    double ms_bus = std::chrono::duration<double, std::milli>(t3 - t2).count();

    std::cout << std::setw(8)  << n
              << " | ins: "    << std::fixed << std::setprecision(3)
              << std::setw(9)  << ms_ins << " ms"
              << " | bus: "    << std::setw(8) << ms_bus << " ms"
              << " | altura: " << arbol.altura() << '\n';
}

// ════════════════════════════════════════════════════════════════════════
// MAIN
// ════════════════════════════════════════════════════════════════════════
int main() {
    std::cout << "=== BST Sistema Academico UNA-PUNO (C++17) ===\n\n";

    ArbolAcademico arbol;

    // ── Actividad 12: los mismos 7 registros que Python ─────────────────
    arbol.insertar({20210500, "Mamani Quispe, Juan",   "Ing. Sistemas", 15.8f, 120, EstadoAcademico::ACTIVO,     "2021-I"});
    arbol.insertar({20210300, "Huanca Apaza, Maria",   "Ing. Civil",    14.2f, 110, EstadoAcademico::ACTIVO,     "2021-I"});
    arbol.insertar({20210700, "Condori Flores, Pedro", "Medicina",      17.1f, 130, EstadoAcademico::ACTIVO,     "2021-I"});
    arbol.insertar({20210100, "Ticona Lupaca, Rosa",   "Contabilidad",  12.0f,  90, EstadoAcademico::SUSPENDIDO, "2021-I"});
    arbol.insertar({20210400, "Larico Ccama, Carlos",  "Ing. Sistemas", 16.5f, 115, EstadoAcademico::ACTIVO,     "2021-I"});
    arbol.insertar({20210600, "Cutipa Vargas, Elena",  "Agronomia",     13.7f, 100, EstadoAcademico::ACTIVO,     "2021-I"});
    arbol.insertar({20210900, "Pari Choque, Luis",     "Ing. Sistemas", 18.3f, 140, EstadoAcademico::EGRESADO,   "2021-I"});

    // ── Estructura ASCII ─────────────────────────────────────────────────
    arbol.imprimirArbol();

    // ── In-Order ─────────────────────────────────────────────────────────
    std::cout << "\n-- In-Order (ordenado por codigo) --\n";
    std::cout << std::left
              << std::setw(12) << "CODIGO"
              << std::setw(35) << "NOMBRE"
              << std::setw(20) << "ESCUELA"
              << "PPA\n"
              << std::string(72, '-') << '\n';
    for (const auto& e : arbol.inOrder()) e.print();

    // ── Pre-Order y Post-Order ───────────────────────────────────────────
    std::cout << "\n-- Pre-Order --\n";
    for (const auto& e : arbol.preOrder())  std::cout << e.codigo << " ";
    std::cout << "\n\n-- Post-Order --\n";
    for (const auto& e : arbol.postOrder()) std::cout << e.codigo << " ";
    std::cout << "\n\n-- BFS (nivel por nivel) --\n";
    for (const auto& e : arbol.bfs())       std::cout << e.codigo << " ";
    std::cout << '\n';

    // ── Búsqueda ─────────────────────────────────────────────────────────
    std::cout << "\n-- Busqueda --\n";
    auto res = arbol.buscar(20210700);
    if (res) { std::cout << "Encontrado: "; res->print(); }

    auto noExiste = arbol.buscar(99999999);
    std::cout << "Buscar 99999999: "
              << (noExiste.has_value() ? "encontrado" : "no encontrado") << '\n';

    // ── Rango PPA ────────────────────────────────────────────────────────
    std::cout << "\n-- Estudiantes con PPA >= 15.0 --\n";
    for (const auto& e : arbol.porRangoPPA(15.0f)) e.print();

    // ── Rango de código ───────────────────────────────────────────────────
    std::cout << "\n-- Rango de codigo [20210400, 20210700] --\n";
    for (const auto& e : arbol.buscarRangoCodigo(20210400, 20210700)) e.print();

    // ── Máximo ───────────────────────────────────────────────────────────
    std::cout << "\n-- Maximo --\n";
    auto mx = arbol.maximo();
    if (mx) { std::cout << "Codigo maximo: "; mx->print(); }

    // ── Estadísticas ─────────────────────────────────────────────────────
    std::cout << "\n-- Estadisticas --\n";
    arbol.estadisticas();

    // ── Eliminar nodo con dos hijos ───────────────────────────────────────
    std::cout << "\n-- Eliminando codigo 20210300 --\n";
    arbol.eliminar(20210300);
    std::cout << "Nodos restantes: " << arbol.inOrder().size() << '\n';
    std::cout << "In-Order: ";
    for (const auto& e : arbol.inOrder()) std::cout << e.codigo << " ";
    std::cout << '\n';

    // ── Tabla de verificación Python vs C++ ──────────────────────────────
    std::cout << "\n========================================\n";
    std::cout << "  VERIFICACION Python vs C++\n";
    std::cout << "========================================\n";
    auto io   = arbol.inOrder();
    std::cout << "In-order primer codigo : " << io.front().codigo  << "  (esperado 20210100)\n";
    std::cout << "In-order ultimo codigo : " << io.back().codigo   << "  (esperado 20210900)\n";
    std::cout << "Nodos tras eliminar    : " << io.size()          << "  (esperado 6)\n";

    // ── Actividad 13: Benchmark ───────────────────────────────────────────
    std::cout << "\n========================================\n";
    std::cout << "  BENCHMARK (Actividad 13)\n";
    std::cout << "========================================\n";
    std::cout << std::setw(8) << "N"
              << " | Insercion       | Busqueda        | Altura\n";
    std::cout << std::string(55, '-') << '\n';
    for (int n : {100, 1000, 10000, 100000})
        benchmark(n);

    return 0;
}
