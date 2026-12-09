#include <iostream>
#include <ProjectAlpha/Hashende_menge.hpp>

using namespace ProjectAlpha;
int main(){
     //Menge mit int erzeugen
     Hashende_menge<int> menge;
     // Verschiedene Werte einfügen und removen und rpint funktion testen
     menge.insert(1);
     menge.print();
     menge.insert(0);
     menge.insert(2);
     menge.insert(3);
     menge.insert(4);
     menge.insert(5);
     menge.print();
     menge.insert(10);
     menge.insert(786);
     menge.print();
     menge.remove(2);
     menge.remove(10);
     menge.print();
 
     menge.remove(786);
     menge.remove(5);
     menge.remove(4);
     menge.remove(3);
     menge.remove(1);
     menge.print();
 
 
     menge.insert(0);
     menge.print();
 
 
     // Kurzer Test für Menge mit chars 
     Hashende_menge<char> full;
     full.insert('H');
     full.insert('A');
     full.insert('L');
     full.insert('O');
     full.print();
     full.remove('H');
     full.print();
}
