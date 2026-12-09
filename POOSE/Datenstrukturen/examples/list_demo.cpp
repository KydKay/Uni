#include <ProjectAlpha/List.hpp>
#include <iostream>
using namespace ProjectAlpha;
int main(){
    // Liste für int erzeugen
    List<int> list;

    //einfügen von Elementen an verschiedenen Stellen
    list.print();
    list.insert_front(3);
    list.print();
    list.insert_front(1);
    list.print();
    list.insert_after(list.get_first(),2);
    list.print();


    // Liste mit chars erzeugen
    List<char> fist;
    fist.insert_front('g');
    fist.insert_front('f'),
    fist.insert_after(fist.get_first(), 'i');
    fist.print();

    // Iterator testen
    auto iter = fist.begin();
    for(const auto& i : fist){
        std::cout << i << "->";
    }
    std::cout << "null" << std::endl;
    
}