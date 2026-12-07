#include <exception>
#include <iostream>
#include "../include/Menu.hpp"

// Usage : ./main [fichier_par_defaut.txt]
int main(int argc, char* argv[]) {
    try {
        Menu menu(argc > 1 ? argv[1] : "grille.txt");
        menu.executer();
    } catch (const std::exception& e) {
        std::cerr << "Erreur fatale : " << e.what() << "\n";
        return 1;
    }
    return 0;
}
