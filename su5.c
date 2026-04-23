#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct Product {
    char name[50];
    double price;
    int id;
    int is_available;
};

struct Order {
    char address[50];
    int product_id;
    int is_processed;
};

struct Employee {
    int id;
    double hourly_rate;
    double hours_worked;
    double weekly_salary;
};

void zad1() {
    int guests;
    printf("Vavedete broi gosti: ");
    scanf("%d", &guests);

    int chairs = 0, tables = 0, cups = 0, dishes = 0;
    double spent = 0.0;
    char item[50];

    printf("Vavejdaite predmeti (Chair, Table, Cups, Dishes) ili PARTY! za krai:\n");
    while (1) {
        scanf("%s", item);
        if (strcmp(item, "PARTY!") == 0) {
            break;
        }
        if (strcmp(item, "Chair") == 0) { 
            chairs++; spent += 13.99; 
        }
        else if (strcmp(item, "Table") == 0) { 
            tables++; spent += 42.00; 
        }
        else if (strcmp(item, "Cups") == 0) { 
            cups += 6; spent += 5.98; 
        }
        else if (strcmp(item, "Dishes") == 0) { 
            dishes += 6; spent += 21.02; 
        }
    }
    printf("Spent: %.2f\n", spent);
    int need_t = ceil((double)guests / 8) - tables;
    int need_c = guests - chairs;

    int need_cups = ceil((double)(guests - cups) / 6);
    int need_d = ceil((double)(guests - dishes) / 6);

    if (need_t > 0) {
        printf("%d Table\n", need_t);
    }

    if (need_c > 0) {
        printf("%d Chairs\n", need_c);
    }

    if (need_cups > 0) {
        printf("%d Cups (paket ot 6)\n", need_cups);
    }

    if (need_d > 0) {
        printf("%d Dishes (paket ot 6)\n", need_d);
    }

}

void zad2(){

    struct Product products[100];
    struct Order orders[100];
    int p_count = 0, o_count = 0;
    char command[20];

    printf("Komandi: Product, Order, END\n");

    while (1) {
        printf("Komanda: \n");
        if (scanf(" %s", command) != 1) {
            break;
        }

        if (strcmp(command, "END") == 0) {
            break;
        }

        if (strcmp(command, "Product") == 0) {
            if (p_count >= 100) {
                printf("Greshka: Masivat s produkti e palen!\n");
                continue;
            }

            printf("Vavedete ime, cena i ID na produkta:\n");
            scanf(" %s %lf %d", products[p_count].name, &products[p_count].price, &products[p_count].id);

            for (int i = 0; i < o_count; i++) {
                if (orders[i].product_id == products[p_count].id) {
                    printf("Avtomatichna porachka: Client %s poluchi %s ---\n", 
                           orders[i].address, products[p_count].name);
                    orders[i] = orders[o_count - 1];
                    o_count--;
                    i--; 
                }
            }
            p_count++;
            printf("Produktat e dobaven uspeshno.\n");

        } else if (strcmp(command, "Order") == 0) {
            char addr[100];
            int p_id;
            printf("Vavedete adres i ID na produkta:\n");
            scanf(" %s %d", addr, &p_id);

            int found = 0;

            for (int i = 0; i < p_count; i++) {
                if (products[i].id == p_id) {
                    printf("Izpulnena: Client %s ordered %s (Cena: %.2f)\n", 
                           addr, products[i].name, products[i].price);
                    found = 1;
                    break;
                }
            }

            if (!found) {
                if (o_count >= 100) {
                    printf("Greshka: Masivat s porachki e palen!\n");
                } else {
                    printf("Produkta lipsva. Dobavena v spisaka s chakashti.\n");
                    strcpy(orders[o_count].address, addr);
                    orders[o_count].product_id = p_id;
                    o_count++;
                }
            }
        } else {
            printf("Nepoznata komanda!\n");
        }
    }

    printf("\nObshto produkti: %d, Chakashti porachki: %d\n", p_count, o_count);
    
}

void zad3(){

    FILE *ftext = fopen("input.txt", "r");
    if (ftext == NULL) {
        printf("Greshka: Failut input.txt ne beshe nameren!\n");
        return 1;
    }

    char **words = NULL;
    int count = 0;
    char current[51];
    char last_char = '\0';

    while (fscanf(ftext, "%50s", current) == 1) {
        
        if (count == 0 || current[0] == last_char) {
            char **temp = realloc(words, (count + 1) * sizeof(char *));
            if (temp == NULL) break;
            words = temp;

            words[count] = malloc(strlen(current) + 1);
            strcpy(words[count], current);
            
            last_char = current[strlen(current) - 1];
            count++;
        }
    }
    fclose(ftext);

    FILE *fbin = fopen("words.bin", "wb");
    if (fbin == NULL) return 1;

    for (int i = 0; i < count; i++) {
        fwrite(words[i], sizeof(char), strlen(words[i]), fbin);
        if (i < count - 1) {
            char space = ' ';
            fwrite(&space, sizeof(char), 1, fbin);
        }
        free(words[i]); 
    }
    free(words);
    fclose(fbin);

    printf("Zapisani %d dumi v words.bin.\n", count);

    printf("\nSudarzhanie na words.bin:\n");
    FILE *fbin_read = fopen("words.bin", "rb");
    if (fbin_read != NULL) {
        int ch;
        while ((ch = fgetc(fbin_read)) != EOF) {
            putchar(ch);
        }
        fclose(fbin_read);
        printf("\n");
    }
}

void zad4(){
    
    char inputFileName[100];
    char outputFileName[] = "encoded_output.txt";
    int key;
    FILE *sourceFile, *targetFile;
    char ch;

    printf("Vavedete imeto na faila za kodirane: (zad4.txt e faila)\n");
    scanf("%99s", inputFileName);

    printf("Vavedete kluch (2-10): ");
    scanf("%d", &key);
        

    sourceFile = fopen(inputFileName, "r");
    if (sourceFile == NULL) {
        perror("Greshka pri otvarqne na vhodniq fail.\n");
        return 1;
    }

    targetFile = fopen(outputFileName, "w");
    if (targetFile == NULL) {
        perror("Greshka pri suzdavane na izhodniq fail.\n");
        fclose(sourceFile);
        return 1;
    }

    while ((ch = fgetc(sourceFile)) != EOF) {
        char encodedCh = ch + key;
        fputc(encodedCh, targetFile);
    }

    printf("Failat beshe uspeshno zapisan v '%s'.\n", outputFileName);

    fclose(sourceFile);
    fclose(targetFile);

}

void zad5(){
    char word[100];
    printf("Vavedete duma za poznavane: \n");
    scanf("%s", word);

    int wordLen = strlen(word);
    char display[101];
    for (int i = 0; i < wordLen; i++) {

        display[i] = '_';
    }

    display[wordLen] = '\0';

    int totalGuesses = 0;
    int revealedLetters = 0;
    char guess;

    printf("Dumata ima %d bukvi. Imate maximum %d opita.\n", wordLen, wordLen + 2);

    while (revealedLetters < wordLen) {

        printf("Duma: ");

        for (int i = 0; i < wordLen; i++) {
            printf("%c ", display[i]);
        }

        printf("\nVavedete bukva: ");
        scanf(" %c", &guess);
        totalGuesses++;

        int found = 0;

        for (int i = 0; i < wordLen; i++) {

            if (word[i] == guess && display[i] == '_') {
                display[i] = guess;
                revealedLetters++;
                found = 1;
            }
        }

        if (found) {
            printf("Poznahte bukva!\n");
        } else {
            printf("Bukvata q nqma ili veche e bila vavejdana.\n");
        }
    }

    int maxAllowed = wordLen + 2;

    printf("\nDumata beshe: %s\n", word);
    printf("Obsht broi opiti: %d (Limit za pobeda: %d)\n", totalGuesses, maxAllowed);

    if (totalGuesses <= maxAllowed) {
        printf("Ti pechelish.\n");
    } else {
        printf("Ti gubish.\n");
    }
}

void zad6(){

    char s1[100], s2[100];
    int count[256] = {0};
    int is_anagram = 1;

    printf("Vavedete purvata duma: ");
    scanf("%s", s1);

    printf("Vavedete vtorata duma: ");
    scanf("%s", s2);

    if (strlen(s1) != strlen(s2)) {
        is_anagram = 0;
    } else {

        for (int i = 0; s1[i] != '\0'; i++) {
            count[(unsigned char)s1[i]]++;
            count[(unsigned char)s2[i]]--;
        }

        for (int i = 0; i < 256; i++) {
            if (count[i] != 0) {
                is_anagram = 0;
                break;
            }
        }
    }

    if (is_anagram) {
        printf("Rezultat: 1\n");
    } else {
        printf("Rezultat: 0\n");
    }
}

void zad7(){

    FILE *file;
    struct Employee emp;
    int choice;

    while (1) {

        printf("\nUpravlenie na satrudnici:\n");
        printf("\n1. Dobavqne na nov satrudnik");
        printf("\n2. Izchislqvane i izvejdane na zaplati");
        printf("\n3. Prekrati programta");
        printf("\nIzbor: ");
        scanf("%d", &choice);

        if (choice == 1) {
            file = fopen("staff.bin", "ab");

            if (file == NULL) {
                printf("Greshka pri otvarqne na faila.\n");
                return;
            }

            printf("Vavedete ID na satrudnika: ");
            scanf("%d", &emp.id);
            printf("Pochasovo plashtane: ");
            scanf("%lf", &emp.hourly_rate);
            printf("Otraboteni chasove za sedmicata: ");
            scanf("%lf", &emp.hours_worked);

            emp.weekly_salary = 0;

            fwrite(&emp, sizeof(struct Employee), 1, file);
            fclose(file);
            printf("Zapisut e dobaven uspeshno.\n");

        } else if (choice == 2) {

            file = fopen("staff.bin", "rb");
            if (file == NULL) {
                printf("Failat e prazen ili ne sashtestvuva.\n");
                continue;
            }

            printf("\n%-10s | %-15s | %-10s | %-15s\n", "ID", "Chasove", "Stavka", "Zaplata (neto)");

            while (fread(&emp, sizeof(struct Employee), 1, file)) {
                double gross_pay = 0;

                if (emp.hours_worked <= 40) {
                    gross_pay = emp.hours_worked * emp.hourly_rate;

                } else {
                    double regular_pay = 40 * emp.hourly_rate;
                    double overtime_hours = emp.hours_worked - 40;
                    double overtime_pay = overtime_hours * (emp.hourly_rate * 1.5);
                    gross_pay = regular_pay + overtime_pay;
                }

                double taxes = gross_pay * (3.65 / 100.0);
                emp.weekly_salary = gross_pay - taxes;
                printf("%-10d | %-15.2f | %-10.2f | %-15.2f lv.\n",
                        emp.id, emp.hours_worked, emp.hourly_rate, emp.weekly_salary);
            }
            fclose(file);

        } else if (choice == 3) {
            break;
        } else {
            printf("Nevaliden izbor!\n");
        }
    }
}


int main(){

    int num;
    printf("Vavedete nomer na zadacha (1-7).");
    scanf(" %d", &num);
    switch(num){

        case 1:
        zad1();
        break;

        case 2:
        zad2();
        break;

        case 3:
        zad3();
        break;

        case 4:
        zad4();
        break;

        case 5:
        zad5();
        break;

        case 6:
        zad6();
        break;

        case 7:
        zad7();
        break;

    }
    return 0;

}