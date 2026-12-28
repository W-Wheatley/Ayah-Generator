#include <iostream>
#include <string> 
#include <thread>
#include <chrono>
#include <sys/ioctl.h>
#include <unistd.h>
#include <clocale>
#include <vector>

using namespace std;



void typeText(string text, int delay2) { // данная функция выводит строки с "эффектом печатной машинки". Принимаются на вход сам текст и задержка в мс
    for  (int i = 0; i < text.length(); i++) {
        
        cout << text[i] << flush; // выводим текущий символ и очищаем буфер 

        this_thread::sleep_for(chrono::milliseconds(delay2)); // пауза в миллисекундах

    }
}




struct Ayah {  // Здесь мы создаем структуру: арабский текст, перевод, номер суры и аята, название суры
    string arabic;
    string text;
    int surahNumber;
    int ayahNumber;
    string surah;
};

extern Ayah ayahs[2];

int main() {
    setlocale(LC_ALL, "");

    int delay = 35;
    cout << "\033[38;2;66;245;132m"; // меняем цвет вывода строк

        
    for (int i = 0; i < size(ayahs); i++) {
            
        // Очистка экрана и возврат курсора в начало
        std::cout << "\033[2J\033[1;1H"; 
        std::cout.flush();

        // Выводим аяты в терминал:
        // cout << ayahs[i].arabic << endl;
        //cout << '"' <<  ayahs[i].text << '"' << endl;
        //cout << ayahs[i].surahNumber << ":" << ayahs[i].ayahNumber << " - " << ayahs[i].surah << endl << endl;
        
        typeText('"'+ayahs[i].text+'"', delay);
        this_thread::sleep_for(chrono::seconds(1));
        cout << endl;
        typeText(to_string(ayahs[i].ayahNumber)+":"+to_string(ayahs[i].surahNumber)+" - "+ayahs[i].surah, delay);

        this_thread::sleep_for(chrono::seconds(2));
        cout << endl; 

    }

    return 0;
}


Ayah ayahs[2] = { // Массив по структуре Ayah. Здесь находятся все аяты
    {
            "بِسْمِ اللَّهِ الرَّحْمَـٰنِ الرَّحِيمِ",
            "Во имя Аллаха, Милостивого, Милосердного!",
            1,
            1,
            "Аль-Фатиха"
            
        },

        {
            "كُلُّ نَفْسٍ ذَائِقَةُ الْمَوْتِ ۗ وَنَبْلُوكُم بِالشَّرِّ وَالْخَيْرِ فِتْنَةً ۖ وَإِلَيْنَا تُرْجَعُونَ",
            "Каждая душа вкусит смерть. Мы испытываем вас добром и злом ради искушения, и к Нам вы будете возвращены.",
            21,
            35,
            "Аль-Анбийа"
            
        },


};