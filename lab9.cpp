#include <stdio.h>
#include <clocale>

void create_file() 
{
    FILE *f;
    f = fopen("F1.txt", "w");

    fputs("Первая строка текста\n", f);
    fputs("Вторая строка текста\n", f);
    fputs("Третья строка текста\n", f);
    fputs("Четвертая строка текста\n", f);
    fputs("Пятая строка текста\n", f);
    fputs("Шестая строка текста\n", f);
    fputs("Седьмая строка текста\n", f);
    fputs("Восьмая строка текста\n", f);
    fputs("Девятая строка текста\n", f);
    fputs("Десятая строка программирование\n", f);

    fclose(f);
}

void print_file(char *name) {
    FILE *f;
    char buf[255];

    f = fopen(name, "r");
    while (fgets(buf, 255, f) != NULL) {
        printf("%s", buf);
    }
    fclose(f);
}

void copy_file() 
{
    FILE *in, *out;
    char buf[255];
    int n = 0;

    in = fopen("F1.txt", "r");
    out = fopen("F2.txt", "w");

    while (fgets(buf, 255, in) != NULL) {
        n++;
        if (n >= 4) {
            fputs(buf, out);
        }
    }

    fclose(in);
    fclose(out);
}

int count_last_word() 
{
    FILE *f;
    char buf[255];
    char last[255];
    int i, count = 0;

    f = fopen("F2.txt", "r");
    while (fgets(buf, 255, f) != NULL) {
        for (i = 0; buf[i] != '\0'; i++) {
            last[i] = buf[i];
        }
        last[i] = '\0';
    }
    fclose(f);

    i = 0;
    while (last[i] != '\0') {
        i++;
    }
    i--;

    while (i >= 0 && (last[i] == ' ' || last[i] == '\n')) {
        i--;
    }

    while (i >= 0 && last[i] != ' ' && last[i] != '\n') {
        count++;
        i--;
    }

    return count;
}

int main() 
{
    setlocale(LC_ALL, "ru_RU.utf-8");

    int res;

    create_file();

    printf("Файл F1:\n");
    print_file("F1.txt");

    copy_file();

    printf("\nФайл F2:\n");
    print_file("F2.txt");

    res = count_last_word();
    printf("\nКоличество символов в последнем слове F2: %d\n", res);

    return 0;
}