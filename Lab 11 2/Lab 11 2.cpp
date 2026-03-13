#define _CRT_SECURE_NO_WARNINGS  
#include <iostream>  
#include <cstdio>     
#include <cstring>    
#include <cctype>    


#define MAX_WORDS 50   
#define MAX_LEN 26   


struct WordInfo {
    char word[MAX_LEN];          // само слово в виде строки, оканчивающейся нулём
    int isRootFor[MAX_WORDS];     // массив индексов других слов, для которых данное слово является корнем
    int rootCount;                // количество таких слов (фактический размер заполненной части isRootFor)
};


int main() {
    setlocale(LC_ALL, "Russian");

    const char* testFiles[] = { "test1.txt", "test2.txt", "test3.txt", "test4.txt" };

    // буферы для формирования имён выходных файлов
    char outputName1[50];  // самое длинное корневое слово
    char outputName2[50];  // важное слово

    for (int testNum = 0; testNum < 4; testNum++) {
        FILE* inputFile = fopen(testFiles[testNum], "r");

        if (inputFile == NULL) {
            printf("Не удалось открыть файл %s.\n", testFiles[testNum]);
            continue;  
        }

        // массив для хранения всех слов из текущего файла
        // все поля обнулены
        WordInfo words[MAX_WORDS] = { 0 };

        int wordCount = 0;           // счётчик реально прочитанных слов
        char buffer[MAX_LEN * 4];    // буфер для чтения строк из файла 

        // читает файл построчно, пока не достигнет конца файла или лимита слов
        while (fgets(buffer, sizeof(buffer), inputFile) != NULL && wordCount < MAX_WORDS) {

            buffer[strcspn(buffer, "\n")] = '\0'; // заменяет символ новой строки на \0

            // разбивает строку на отдельные слова (токены)
            char* token = strtok(buffer, " \t");

            // обрабатывает все слова в текущей строке
            while (token != NULL && wordCount < MAX_WORDS) {

                if (strlen(token) > 0) {
                    // копирует слова в массив слов с ограничением длины (не более MAX_LEN-1 символов)
                    strncpy(words[wordCount].word, token, MAX_LEN - 1);
                    words[wordCount].word[MAX_LEN - 1] = '\0';
                    // счетчик корневых слов
                    words[wordCount].rootCount = 0;
                    wordCount++;
                }
                token = strtok(NULL, " \t");
            }
        }
        fclose(inputFile);

        for (int i = 0; i < wordCount; i++) {
            for (int j = 0; j < wordCount; j++) {
                // i - кандидат в корневые слова
                // j - проверяемое слово

                // слово не считается корневым для самого себя
                if (i == j) continue;

                // указатели на строки 
                char* prefix = words[i].word;  // потенциальный префикс
                char* target = words[j].word;  // целевое слово

                // длины слов
                size_t prefixLen = strlen(prefix);
                size_t targetLen = strlen(target);

                if (prefixLen >= targetLen) continue; // префикс короче чем целевое слово

                // проверяет является ли prefix префиксом target
                bool isPrefix = true;

                // сравнивает первые prefixLen символов
                for (size_t k = 0; k < prefixLen; k++) {
                    if (prefix[k] != target[k]) {
                        isPrefix = false;
                        break;  // если символы не совпали, префикс не подходит
                    }
                }

                // если слово i является префиксом слова j
                if (isPrefix) {
                    // запоминает индекс j в массиве isRootFor для слова i
                    words[i].isRootFor[words[i].rootCount] = j;
                    words[i].rootCount++;
                }
            }
        }

        int longestRootIndex = -1;  // индекс самого длинного корневого слова (-1 не найдено)
        int maxLen = 0;              // максимальная длина среди корневых слов

        int mostImportantIndex = -1; // индекс самого важного слова 
        int maxRootCount = 0;         // максимальное количество слов, для которых слово является корнем

        // проходит по всем словам
        for (int i = 0; i < wordCount; i++) {
            // только те слова, которые являются корнями для других
            if (words[i].rootCount > 0) {
                // длина текущего слова
                int len = strlen(words[i].word);
                // проверка для самого длинного корневого слова
                if (len > maxLen) {
                    maxLen = len;
                    longestRootIndex = i;
                }

                // проверка для самого важного слова 
                if (words[i].rootCount > maxRootCount) {
                    maxRootCount = words[i].rootCount;
                    mostImportantIndex = i;
                }
            }
        }

        // формирование имен файлов
        sprintf(outputName1, "output_longest_test%d.txt", testNum + 1);
        sprintf(outputName2, "output_important_test%d.txt", testNum + 1);

        FILE* output1 = fopen(outputName1, "w");
        if (output1 == NULL) {
            printf("Ошибка создания файла %s\n", outputName1);
        }
        else {
            if (longestRootIndex == -1) {
                fprintf(output1, "NO\n");  
            }
            else {
                fprintf(output1, "Самое длинное корневое слово: %s\n", words[longestRootIndex].word);
                fprintf(output1, "Слова, для которых оно является корневым:\n");

                // перебирает все слова, для которых это слово является корнем
                for (int i = 0; i < words[longestRootIndex].rootCount; i++) {
                    int idx = words[longestRootIndex].isRootFor[i];
                    fprintf(output1, "  - %s\n", words[idx].word);
                }
            }
            fclose(output1);  
        }

        FILE* output2 = fopen(outputName2, "w");
        if (output2 == NULL) {
            printf("Ошибка создания файла %s\n", outputName2);
        }
        else {
            if (mostImportantIndex == -1) {
                fprintf(output2, "NO\n");  
            }
            else {
                fprintf(output2, "Самое важное слово: %s\n", words[mostImportantIndex].word);
                fprintf(output2, "Количество слов, для которых оно является корневым: %d\n",
                    words[mostImportantIndex].rootCount);
            }
            fclose(output2);  
        }

        printf("Результаты теста %d сохранены в файлы:\n", testNum + 1);
        printf("  - %s\n", outputName1);
        printf("  - %s\n", outputName2);
    }

    return 0;  
}