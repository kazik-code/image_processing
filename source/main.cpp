#include <fstream>
#include <iostream>
#include <ostream>
#include <vector>
#include <cstdint>

#include "JN/ImageBuffer.hpp"
#include "JN/ImageFilters.hpp"

std::ostream& operator<<(std::ostream& os, const std::vector<uint8_t>& v) {
    for (auto& element : v) {
        os << static_cast<int>(element) << ' ';
    }
    return os;
}
std::ostream& operator<<(std::ostream& os, const uint8_t num) {
    os << static_cast<int>(num);
    return os;
}


inline int calculate_column(int index, int num_of_columns) {
    return index % num_of_columns;
}

inline int calculate_row(int index, int num_of_columns) {
    return index / num_of_columns;
}


inline int index_scrape(int row, int column, int num_of_columns) {
    return row* num_of_columns + column;
}

int main() {

    std::string path1 = "../images/sample.ppm";
    try {
        JN::ImageBuffer image(path1);
        std::cout << "Image loaded successfully!" << std::endl;
        std::cout << "Width: " << image.get_width() 
                  << ", Height: " << image.get_height() 
                  << ", Channels: " << image.get_channels() 
                  << std::endl;


        JN::BrightnessFilter(image.buffer(), 3); 
        /*zmiana o procent nie o wartość, tutaj mam taki problem, ze zeby
        całkowicie "wyciemnić" obraz, wystarczy obnizenie wartości o 100%, natomiast 
        "na intuicje" zwiększenie jasnoći o 100% powinno powodować e obraz będzie cały biały a to następuje dopiero przy grubych tysiącach (w zasadzie nigdy nie jest w pełni biały), nie wiem właściwie czy to 
        poządany efekt czy nie xd

        i do tego, jak bardzo static cast powoduje e te całe "procenty" są mocno dla picu ze względu na 
        duzy błąd zaokrąglenia przy małej rozdzielczości bitowej

        
        */
        image.saveToFile("../images/sample_modified.ppm");
        std::cout << "Modified image saved successfully!" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    std::string path2 = "../images/sample.ppm";
    try {
        JN::ImageBuffer image2(path2);

        JN::GreyScaleFilter(image2.buffer());
        image2.get_channels() = 1;

        /* 

        bardzo mi się nie podoba ze wewnatrz filtrow nie ma jakiejs specyfikacji 
        czy on dalej wyrzuca format P6 czy P5 tylko muszę przez getter 
        modyfikować strzezone pole, jest to rozwiązani emocno tymczasowe, 
        trzeba generalnie przyjrzeć sie getterom w tej klasie

        bo teraz te przez to ze zmodyfikowałem bufor Filtrem Grey to wartości width i height
        zupełnie nie odpowiadają obecnemu boforowi
        naley się te zastanowić czy obecne pola i metody siedzą w odpowiednich specyfikatorach dostępu


        i teraz tez, jeeli będę chciał zrobić łańcuch filtrów, to ju nie wpuszczę tego
        szarego obrazka do dodatkowego filtru brighteness bo brighteness obsługuje tylko P6.
        Trzebaby było albo znowu robić jakiegoś ifa zalenego od channels (znowu problem z dostępem do tego pola)

        */
        image2.saveToFile("../images/sample_grey.ppm");
        std::cout << "Modified image saved successfully!" << std::endl;


    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

}