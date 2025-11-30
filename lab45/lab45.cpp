#include <iostream>
#include <fstream>
#include <string>
#include <regex>

int main() {
    //в≥дкриванн€ вх≥дного файлу дл€ читанн€
    std::ifstream inputFile("input.txt");
    if (!inputFile.is_open()) {
        std::cerr << "file input.txt was opened unsuccessfully, try again" << std::endl;
        return 1;
    }

    //створюЇтьс€ вих≥дний файл дл€ запису
    std::ofstream outputFile("output.txt");
    if (!outputFile.is_open()) {
        std::cerr << "file output.txt was opened or created unsuccessfully, try again" << std::endl;
        return 1;
    }

    std::string line;

    //регул€рний вираз дл€ перев≥рки формату запису
    std::regex validationPattern(R"(^\s*(\d+\.\d)\s*[;:\?]\s*(\d+)\s*[;:\?]\s*(\d+)\s*[;:\?]\s*([A-Za-z0-9]{4,6})\s*[;:\?]\s*(\d+\.\d)\s*[;:\?]\s*(\d+)\s*[;:\?]\s*(\d{4})\s*[;:\?]\s*(\d+\.\d)\s*[;:\?]\s*(\d+\.\d)\s*[;:\?]\s*(\d+\.\d)\s*$)");

    //^\s* ≥ \s*$: ≥гноруютьс€ б≥л≥ символи на початку та в к≥нц≥ р€дка
    // (\d+\.\d): в≥дносна волог≥сть, сила в≥тру, максимальна, середн€ та м≥н≥мальна температура Ч д≥йсн≥ числа з 1 знаком п≥сл€ крапки
    //(\d+): день ≥ м≥с€ць Ч ц≥л≥ числа
    //([A-Za-z0-9]{4,6}): код метеостанц≥њ (4-6 символ≥в, можуть бути латинськ≥ л≥тери або цифри)
    // (\d+): к≥льк≥сть опад≥в Ч ц≥ле число
    // (\d{4}): р≥к Ч чотиризначне ц≥ле число
    //\s*[;:\?]\s*: розд≥льник, €кий може бути ; або : або ?, а також може мати проб≥ли з обох бок≥в


    //регул€рний вираз дл€ точного знаходженн€ коду метеостанц≥њ (четверте поле)
    std::regex codePattern(R"((^\s*\d+\.\d\s*[;:\?]\s*\d+\s*[;:\?]\s*\d+\s*[;:\?]\s*)([A-Za-z0-9]{4,6})(\s*[;:\?]))");

    //регул€рний вираз дл€ зам≥ни вс≥х розд≥льник≥в на ;
    std::regex delimiterPattern(R"(\s*[;:\?]\s*)");

    //обробка кожного р€дка вх≥дного файлу
    while (std::getline(inputFile, line)) {
        //перев≥рка формату р€дка
        if (std::regex_match(line, validationPattern)) {
            std::cout << "correct line: " << line << std::endl;

            //зам≥на коду метеостанц≥њ на *****
            line = std::regex_replace(line, codePattern, "$1*****$3");

            //зам≥на вс≥х розд≥льник≥в на ;
            line = std::regex_replace(line, delimiterPattern, ";");

            //запис уже в≥дформатованого р€дка у вих≥дний файл
            outputFile << line << std::endl;
        }
        else {
            std::cout << "incorrect line: " << line << std::endl;
        }
    }

    inputFile.close();
    outputFile.close();

    std::cout << "process was completed. please, check your output.txt for results:)" << std::endl;

    return 0;
}





