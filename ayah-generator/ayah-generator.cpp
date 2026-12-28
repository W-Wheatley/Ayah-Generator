#include <iostream>
#include <string> 
#include <thread>
#include <chrono>
#include <sys/ioctl.h>
#include <unistd.h>
#include <clocale>
#include <random>
using namespace std;



void typeText(string text, int delay2) { // данная функция выводит строки с "эффектом печатной машинки". Принимаются на вход сам текст и задержка в мс
    for  (int i = 0; i < text.length(); i++) {
        
        cout << text[i] << flush; // выводим текущий символ и очищаем буфер 

        this_thread::sleep_for(chrono::milliseconds(delay2)); // пауза в миллисекундах

    }
}

int randomm() {
    std::random_device rd;
    std::mt19937 gen(rd());

    // Диапазон [0, 100] включительно для целых чисел
    std::uniform_int_distribution<int> dist(0, 5);

    int random_num = dist(gen);
    return random_num;
};


struct Ayah {  // Здесь мы создаем структуру: арабский текст, перевод, номер суры и аята, название суры
    string text;
    int surahNumber;
    int ayahNumber;
    string surah;
};

extern Ayah ayahs[10];

int main() {
    setlocale(LC_ALL, "");

    int delay = 35;
    cout << "\033[38;2;66;245;132m"; // меняем цвет вывода строк

        
    while (true) {
            
        // Очистка экрана и возврат курсора в начало
        std::cout << "\033[2J\033[1;1H"; 
        std::cout.flush();

        // Выводим аяты в терминал:
        int random_ayah = randomm();

        typeText('"'+ayahs[random_ayah].text+'"', delay);
        this_thread::sleep_for(chrono::seconds(1));
        cout << endl;
        typeText(to_string(ayahs[random_ayah].ayahNumber)+":"+to_string(ayahs[random_ayah].surahNumber)+" - "+ayahs[random_ayah].surah, delay);

        this_thread::sleep_for(chrono::seconds(10));
        cout << endl; 

    }

    return 0;
}


Ayah ayahs[10] = { // Массив по структуре Ayah. Здесь находятся все аяты
        {
            "Во имя Аллаха, Милостивого, Милосердного!",
            1,
            1,
            "Аль-Фатиха (Открывающая Книгу)"
            
        },

        {
            "Каждая душа вкусит смерть. Мы испытываем вас добром и злом ради искушения, и к Нам вы будете возвращены.",
            21,
            35,
            "Аль-Анбийа (Пророки)"
            
        },
        {
            "Разве Мы не раскрыли для тебя грудь твою?",
            94,
            1,
            "Аш-Шарх (Раскрытие)"
            
        },
        {
            "И возвещай о милости своего Господа.",
            93,
            11,
            "Ад-Духа (Утро)"
            
        },
        {
            "Воистину, за каждой тягостью наступает облегчение.",
            94,
            5,
            "Аш-Шарх (Раскрытие)"
            
        },
        {
            "Посему, как только освободишься, будь деятелен (как только освободишься от мирских дел, усердно поклоняйся Аллаху)",
            94,
            7,
            "Аш-Шарх (Раскрытие)"
            
        },


};